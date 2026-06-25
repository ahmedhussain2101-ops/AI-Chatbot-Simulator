#include "conversation.h"

Conversation::Conversation(int userId)
    : m_userId(userId), m_conversationId(-1), m_active(false) {}

Conversation::~Conversation() {
    if (m_active)
        end();
}

bool Conversation::start() {
    m_conversationId = DatabaseManager::instance().createConversation(m_userId);
    if (m_conversationId == -1)
        return false;

    m_active    = true;
    m_startTime = QDateTime::currentDateTime();
    return true;
}

void Conversation::end() {
    m_active = false;
}

bool Conversation::addMessage(const QString& sender, const QString& text) {
    if (!m_active || m_conversationId == -1)
        return false;

    return DatabaseManager::instance().saveMessage(m_conversationId, sender, text);
}

QList<Message> Conversation::getHistory() const {
    if (m_conversationId == -1)
        return {};

    return DatabaseManager::instance().getMessages(m_conversationId);
}