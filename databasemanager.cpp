#include "databasemanager.h"
#include <QCryptographicHash>
#include <QDebug>
#include <QtSql/QSqlRecord>

DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager inst;
    return inst;
}

DatabaseManager::~DatabaseManager() {
    close();
}

bool DatabaseManager::initialize(const QString& dbPath) {
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(dbPath);

    if (!m_db.open()) {
        m_lastError = m_db.lastError().text();
        return false;
    }

    return createTables();
}

void DatabaseManager::close() {
    if (m_db.isOpen())
        m_db.close();
}

bool DatabaseManager::createTables() {
    QSqlQuery q;

    // Users table
    if (!q.exec(R"(
        CREATE TABLE IF NOT EXISTS users (
            user_id  INTEGER PRIMARY KEY AUTOINCREMENT,
            username TEXT    UNIQUE NOT NULL,
            password TEXT    NOT NULL
        )
    )")) {
        m_lastError = q.lastError().text();
        return false;
    }

    // Conversations table
    if (!q.exec(R"(
        CREATE TABLE IF NOT EXISTS conversations (
            conversation_id INTEGER PRIMARY KEY AUTOINCREMENT,
            user_id         INTEGER NOT NULL,
            timestamp       TEXT    NOT NULL,
            FOREIGN KEY (user_id) REFERENCES users(user_id)
        )
    )")) {
        m_lastError = q.lastError().text();
        return false;
    }

    // Messages table
    if (!q.exec(R"(
        CREATE TABLE IF NOT EXISTS messages (
            message_id      INTEGER PRIMARY KEY AUTOINCREMENT,
            conversation_id INTEGER NOT NULL,
            sender          TEXT    NOT NULL,
            message_text    TEXT    NOT NULL,
            timestamp       TEXT    NOT NULL,
            FOREIGN KEY (conversation_id) REFERENCES conversations(conversation_id)
        )
    )")) {
        m_lastError = q.lastError().text();
        return false;
    }

    return true;
}

QString DatabaseManager::hashPassword(const QString& password) const {
    QByteArray hash = QCryptographicHash::hash(
        password.toUtf8(), QCryptographicHash::Sha256);
    return QString(hash.toHex());
}

bool DatabaseManager::registerUser(const QString& username, const QString& password) {
    if (userExists(username)) {
        m_lastError = "Username already taken.";
        return false;
    }

    QSqlQuery q;
    q.prepare("INSERT INTO users (username, password) VALUES (:u, :p)");
    q.bindValue(":u", username);
    q.bindValue(":p", hashPassword(password));

    if (!q.exec()) {
        m_lastError = q.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::loginUser(const QString& username, const QString& password, int& outUserId) {
    QSqlQuery q;
    q.prepare("SELECT user_id FROM users WHERE username = :u AND password = :p");
    q.bindValue(":u", username);
    q.bindValue(":p", hashPassword(password));

    if (!q.exec() || !q.next()) {
        m_lastError = "Invalid username or password.";
        return false;
    }

    outUserId = q.value(0).toInt();
    return true;
}

bool DatabaseManager::userExists(const QString& username) {
    QSqlQuery q;
    q.prepare("SELECT COUNT(*) FROM users WHERE username = :u");
    q.bindValue(":u", username);
    q.exec();
    q.next();
    return q.value(0).toInt() > 0;
}

bool DatabaseManager::deleteUser(int userId) {
    deleteAllConversations(userId);
    QSqlQuery q;
    q.prepare("DELETE FROM users WHERE user_id = :id");
    q.bindValue(":id", userId);
    return q.exec();
}

int DatabaseManager::createConversation(int userId) {
    QSqlQuery q;
    q.prepare("INSERT INTO conversations (user_id, timestamp) VALUES (:uid, :ts)");
    q.bindValue(":uid", userId);
    q.bindValue(":ts", QDateTime::currentDateTime().toString(Qt::ISODate));

    if (!q.exec()) {
        m_lastError = q.lastError().text();
        return -1;
    }
    return q.lastInsertId().toInt();
}

QList<ConversationRecord> DatabaseManager::getConversations(int userId) {
    QList<ConversationRecord> list;
    QSqlQuery q;
    q.prepare("SELECT conversation_id, user_id, timestamp FROM conversations "
              "WHERE user_id = :uid ORDER BY timestamp DESC");
    q.bindValue(":uid", userId);
    q.exec();

    while (q.next()) {
        ConversationRecord r;
        r.id        = q.value(0).toInt();
        r.userId    = q.value(1).toInt();
        r.timestamp = QDateTime::fromString(q.value(2).toString(), Qt::ISODate);
        list.append(r);
    }
    return list;
}

bool DatabaseManager::deleteConversation(int conversationId) {
    QSqlQuery q;
    q.prepare("DELETE FROM messages WHERE conversation_id = :cid");
    q.bindValue(":cid", conversationId);
    q.exec();

    q.prepare("DELETE FROM conversations WHERE conversation_id = :cid");
    q.bindValue(":cid", conversationId);
    return q.exec();
}

bool DatabaseManager::deleteAllConversations(int userId) {
    // Delete messages belonging to user's conversations
    QSqlQuery q;
    q.prepare("DELETE FROM messages WHERE conversation_id IN "
              "(SELECT conversation_id FROM conversations WHERE user_id = :uid)");
    q.bindValue(":uid", userId);
    q.exec();

    q.prepare("DELETE FROM conversations WHERE user_id = :uid");
    q.bindValue(":uid", userId);
    return q.exec();
}

bool DatabaseManager::saveMessage(int conversationId, const QString& sender, const QString& text) {
    QSqlQuery q;
    q.prepare("INSERT INTO messages (conversation_id, sender, message_text, timestamp) "
              "VALUES (:cid, :sender, :text, :ts)");
    q.bindValue(":cid",    conversationId);
    q.bindValue(":sender", sender);
    q.bindValue(":text",   text);
    q.bindValue(":ts",     QDateTime::currentDateTime().toString(Qt::ISODate));

    if (!q.exec()) {
        m_lastError = q.lastError().text();
        return false;
    }
    return true;
}

QList<Message> DatabaseManager::getMessages(int conversationId) {
    QList<Message> list;
    QSqlQuery q;
    q.prepare("SELECT message_id, conversation_id, sender, message_text, timestamp "
              "FROM messages WHERE conversation_id = :cid ORDER BY message_id ASC");
    q.bindValue(":cid", conversationId);
    q.exec();

    while (q.next()) {
        Message m;
        m.id             = q.value(0).toInt();
        m.conversationId = q.value(1).toInt();
        m.sender         = q.value(2).toString();
        m.text           = q.value(3).toString();
        m.timestamp      = QDateTime::fromString(q.value(4).toString(), Qt::ISODate);
        list.append(m);
    }
    return list;
}