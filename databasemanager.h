#pragma once
#include <QString>
#include <QList>
#include <QPair>
#include <QDateTime>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>

struct Message {
    int id;
    int conversationId;
    QString sender;
    QString text;
    QDateTime timestamp;
};

struct ConversationRecord {
    int id;
    int userId;
    QDateTime timestamp;
};

class DatabaseManager {
public:
    static DatabaseManager& instance();

    bool initialize(const QString& dbPath = "chatbot.db");
    void close();

    // User operations
    bool registerUser(const QString& username, const QString& password);
    bool loginUser(const QString& username, const QString& password, int& outUserId);
    bool userExists(const QString& username);
    bool deleteUser(int userId);

    // Conversation operations
    int  createConversation(int userId);
    QList<ConversationRecord> getConversations(int userId);
    bool deleteConversation(int conversationId);
    bool deleteAllConversations(int userId);

    // Message operations
    bool saveMessage(int conversationId, const QString& sender, const QString& text);
    QList<Message> getMessages(int conversationId);

    QString lastError() const { return m_lastError; }

private:
    DatabaseManager() = default;
    ~DatabaseManager();
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    bool createTables();
    QString hashPassword(const QString& password) const;

    QSqlDatabase m_db;
    QString m_lastError;
};