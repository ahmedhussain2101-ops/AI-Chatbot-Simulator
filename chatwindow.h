#pragma once
#include <QWidget>
#include <QListWidgetItem>
#include <memory>
#include "user.h"
#include "chatbot.h"
#include "conversation.h"

namespace Ui { class ChatWindow; }

class ChatWindow : public QWidget {
    Q_OBJECT

public:
    explicit ChatWindow(const User& user, QWidget* parent = nullptr);
    ~ChatWindow();

signals:
    void logoutRequested();

private slots:
    void onSendClicked();
    void onBotTypeChanged(int index);
    void onNewChatClicked();
    void onViewHistoryClicked();
    void onDeleteConversationClicked();
    void onDeleteAllClicked();
    void onHistoryItemClicked(QListWidgetItem* item);
    void onReturnPressed();

private:
    void createNewBot(int typeIndex);
    void appendMessage(const QString& sender, const QString& text);
    void loadHistoryList();
    void loadConversationMessages(int conversationId);
    void showStatus(const QString& msg, bool error = false);

    Ui::ChatWindow*               ui;
    User                          m_user;
    std::unique_ptr<Chatbot>      m_bot;
    std::unique_ptr<Conversation> m_conversation;
    bool                          m_viewingHistory = false;
};