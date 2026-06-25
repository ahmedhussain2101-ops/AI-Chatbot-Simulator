#pragma once
#include <QString>
#include <QList>
#include <QDateTime>
#include "databasemanager.h"

// Manages a single chat session
class Conversation {
public:
    explicit Conversation(int userId);
    ~Conversation();

    bool start();
    void end();

    bool addMessage(const QString& sender, const QString& text);
    QList<Message> getHistory() const;

    int  getConversationId() const { return m_conversationId; }
    bool isActive()          const { return m_active; }
    QDateTime getStartTime() const { return m_startTime; }

private:
    int       m_userId;
    int       m_conversationId;
    bool      m_active;
    QDateTime m_startTime;
};