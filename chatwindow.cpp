#include "chatwindow.h"
#include "ui_chatwindow.h"
#include "greetingsbot.h"
#include "faqsbot.h"
#include "databasemanager.h"
#include <QScrollBar>
#include <QMessageBox>
#include <QDateTime>
#include <QListWidgetItem>

ChatWindow::ChatWindow(const User& user, QWidget* parent)
    : QWidget(parent), ui(new Ui::ChatWindow), m_user(user)
{
    ui->setupUi(this);

    ui->userLabel->setText(QString("👤  %1").arg(m_user.getUsername()));

    connect(ui->sendButton,       &QPushButton::clicked,
            this, &ChatWindow::onSendClicked);
    connect(ui->inputField,       &QLineEdit::returnPressed,
            this, &ChatWindow::onReturnPressed);
    connect(ui->botTypeCombo,     QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ChatWindow::onBotTypeChanged);
    connect(ui->newChatButton,    &QPushButton::clicked,
            this, &ChatWindow::onNewChatClicked);
    connect(ui->historyButton,    &QPushButton::clicked,
            this, &ChatWindow::onViewHistoryClicked);
    connect(ui->deleteConvButton, &QPushButton::clicked,
            this, &ChatWindow::onDeleteConversationClicked);
    connect(ui->deleteAllButton,  &QPushButton::clicked,
            this, &ChatWindow::onDeleteAllClicked);
    connect(ui->historyList,      &QListWidget::itemClicked,
            this, &ChatWindow::onHistoryItemClicked);
    connect(ui->logoutButton,     &QPushButton::clicked,
            this, &ChatWindow::logoutRequested);

    createNewBot(0);
    onNewChatClicked();
}

ChatWindow::~ChatWindow() {
    delete ui;
}

void ChatWindow::createNewBot(int typeIndex) {
    if (typeIndex == 0) {
        m_bot = std::make_unique<GreetingBot>();
        ui->botLabel->setText("🤝 GreetingBot");
    } else {
        m_bot = std::make_unique<FAQBot>();
        ui->botLabel->setText("❓ FAQBot");
    }
}

void ChatWindow::onBotTypeChanged(int index) {
    createNewBot(index);
    showStatus(QString("Switched to %1 — starting new chat…").arg(m_bot->getBotType()));
    onNewChatClicked();
}

void ChatWindow::onNewChatClicked() {
    m_viewingHistory = false;
    ui->historyList->setVisible(false);
    ui->chatDisplay->clear();

    // Always sync bot with current combo selection
    createNewBot(ui->botTypeCombo->currentIndex());

    m_conversation = std::make_unique<Conversation>(m_user.getId());
    m_conversation->start();

    appendMessage("System", QString("New conversation started — %1")
                                .arg(QDateTime::currentDateTime().toString("dd MMM yyyy, hh:mm")));

    // Send a welcome message from whichever bot is active
    QString welcome = m_bot->getReply("hello");
    appendMessage(m_bot->getName(), welcome);
    m_conversation->addMessage("Bot", welcome);

    ui->inputField->setEnabled(true);
    ui->sendButton->setEnabled(true);
    ui->inputField->setFocus();
    showStatus(QString("New chat started with %1").arg(m_bot->getBotType()));
}

void ChatWindow::onSendClicked() {
    QString text = ui->inputField->text().trimmed();
    if (text.isEmpty()) return;
    if (m_viewingHistory) {
        showStatus("Start a new chat to send messages.", true);
        return;
    }

    ui->inputField->clear();
    appendMessage("You", text);
    m_conversation->addMessage("User", text);

    // Polymorphism: same call — different bot behaviour
    QString reply = m_bot->getReply(text);
    appendMessage(m_bot->getName(), reply);
    m_conversation->addMessage("Bot", reply);
}

void ChatWindow::onReturnPressed() {
    onSendClicked();
}

void ChatWindow::onViewHistoryClicked() {
    bool visible = !ui->historyList->isVisible();
    ui->historyList->setVisible(visible);
    if (visible) loadHistoryList();
}

void ChatWindow::loadHistoryList() {
    ui->historyList->clear();
    auto convs = DatabaseManager::instance().getConversations(m_user.getId());

    if (convs.isEmpty()) {
        ui->historyList->addItem("No conversations yet");
        return;
    }
    for (const auto& c : convs) {
        QString label = QString("Chat #%1\n%2")
        .arg(c.id)
            .arg(c.timestamp.toString("dd MMM, hh:mm"));
        QListWidgetItem* item = new QListWidgetItem(label);
        item->setData(Qt::UserRole, c.id);
        ui->historyList->addItem(item);
    }
}

void ChatWindow::onHistoryItemClicked(QListWidgetItem* item) {
    int convId = item->data(Qt::UserRole).toInt();
    if (convId <= 0) return;
    loadConversationMessages(convId);
}

void ChatWindow::loadConversationMessages(int conversationId) {
    m_viewingHistory = true;
    ui->chatDisplay->clear();
    ui->inputField->setEnabled(false);
    ui->sendButton->setEnabled(false);

    appendMessage("System", QString("Viewing history — Conversation #%1").arg(conversationId));

    auto messages = DatabaseManager::instance().getMessages(conversationId);
    if (messages.isEmpty()) {
        appendMessage("System", "This conversation has no messages.");
        return;
    }
    for (const auto& msg : messages) {
        appendMessage((msg.sender == "User") ? "You" : "Bot", msg.text);
    }
    showStatus("Viewing history — click New Chat to resume");
}

void ChatWindow::onDeleteConversationClicked() {
    if (!m_conversation || m_conversation->getConversationId() == -1) {
        showStatus("No active conversation to delete.", true);
        return;
    }
    auto btn = QMessageBox::question(this, "Delete Conversation",
                                     "Delete the current conversation? This cannot be undone.",
                                     QMessageBox::Yes | QMessageBox::No);

    if (btn == QMessageBox::Yes) {
        DatabaseManager::instance().deleteConversation(m_conversation->getConversationId());
        m_conversation.reset();
        ui->chatDisplay->clear();
        ui->inputField->setEnabled(false);
        ui->sendButton->setEnabled(false);
        m_viewingHistory = false;
        appendMessage("System", "Conversation deleted. Click New Chat to start again.");
        showStatus("Conversation deleted");
    }
}

void ChatWindow::onDeleteAllClicked() {
    auto btn = QMessageBox::warning(this, "Delete All Conversations",
                                    "This will permanently delete ALL your conversations. Are you sure?",
                                    QMessageBox::Yes | QMessageBox::No);

    if (btn == QMessageBox::Yes) {
        DatabaseManager::instance().deleteAllConversations(m_user.getId());
        m_conversation.reset();
        ui->chatDisplay->clear();
        ui->inputField->setEnabled(false);
        ui->sendButton->setEnabled(false);
        m_viewingHistory = false;
        ui->historyList->clear();
        appendMessage("System", "All conversations deleted. Click New Chat to begin.");
        showStatus("All conversations deleted");
    }
}

void ChatWindow::appendMessage(const QString& sender, const QString& text) {
    QString bgUser = "#e8f5e9";   // green tint — user
    QString bgGreet = "#e8eaf6";  // indigo tint — GreetingBot
    QString bgFaq   = "#fce4ec";  // pink tint  — FAQBot
    QString bgSys  = "#fff9c4";   // yellow     — System
    QString bg;
    QString align  = "left";

    if (sender == "You")           { bg = bgUser; align = "right"; }
    else if (sender == "System")   { bg = bgSys; }
    else if (sender == "FAQBot")   { bg = bgFaq; }
    else                           { bg = bgGreet; }   // GreetingBot or any other bot

    QString html = QString(
                       "<div style='margin:6px 0; text-align:%1;'>"
                       "<div style='display:inline-block; background:%2; border-radius:10px; "
                       "padding:8px 14px; max-width:80%%; color:#263238; font-size:13px;'>"
                       "<b style='font-size:11px; color:#78909c;'>%3</b><br>%4"
                       "</div></div>"
                       ).arg(align, bg, sender, text.toHtmlEscaped().replace("\n", "<br>"));

    ui->chatDisplay->append(html);
    ui->chatDisplay->verticalScrollBar()->setValue(
        ui->chatDisplay->verticalScrollBar()->maximum());
}

void ChatWindow::showStatus(const QString& msg, bool error) {
    ui->statusLabel->setText(msg);
    ui->statusLabel->setStyleSheet(error
                                       ? "color: #e74c3c; font-size: 11px;"
                                       : "color: #9fa8da; font-size: 11px;");
}