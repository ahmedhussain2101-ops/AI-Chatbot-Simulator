#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "databasemanager.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow),
    m_loginWindow(nullptr), m_chatWindow(nullptr)
{
    ui->setupUi(this);
    setWindowTitle("AI Chatbot Simulator");
    setMinimumSize(900, 620);

    setupDatabase();

    m_loginWindow = new LoginWindow;
    ui->stackedWidget->addWidget(m_loginWindow);
    ui->stackedWidget->setCurrentWidget(m_loginWindow);

    connect(m_loginWindow, &LoginWindow::loginSuccess,
            this, &MainWindow::onLoginSuccess);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::setupDatabase() {
    if (!DatabaseManager::instance().initialize("chatbot.db")) {
        QMessageBox::critical(nullptr, "Database Error",
                              "Failed to open database:\n" + DatabaseManager::instance().lastError());
    }
}

void MainWindow::onLoginSuccess(User user) {
    if (m_chatWindow) {
        ui->stackedWidget->removeWidget(m_chatWindow);
        delete m_chatWindow;
        m_chatWindow = nullptr;
    }

    m_chatWindow = new ChatWindow(user);
    connect(m_chatWindow, &ChatWindow::logoutRequested,
            this, &MainWindow::onLogoutRequested);

    ui->stackedWidget->addWidget(m_chatWindow);
    ui->stackedWidget->setCurrentWidget(m_chatWindow);
}

void MainWindow::onLogoutRequested() {
    ui->stackedWidget->setCurrentWidget(m_loginWindow);
    if (m_chatWindow) {
        ui->stackedWidget->removeWidget(m_chatWindow);
        delete m_chatWindow;
        m_chatWindow = nullptr;
    }
}