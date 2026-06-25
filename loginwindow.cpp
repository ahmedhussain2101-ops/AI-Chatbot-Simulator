#include "loginwindow.h"
#include "ui_loginwindow.h"
#include "databasemanager.h"

LoginWindow::LoginWindow(QWidget* parent)
    : QWidget(parent), ui(new Ui::LoginWindow)
{
    ui->setupUi(this);

    connect(ui->loginButton,         &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    connect(ui->loginPasswordEdit,   &QLineEdit::returnPressed, this, &LoginWindow::onLoginClicked);
    connect(ui->switchToRegisterButton, &QPushButton::clicked, this, &LoginWindow::onSwitchToRegister);

    connect(ui->registerButton,      &QPushButton::clicked, this, &LoginWindow::onRegisterClicked);
    connect(ui->regConfirmEdit,      &QLineEdit::returnPressed, this, &LoginWindow::onRegisterClicked);
    connect(ui->switchToLoginButton, &QPushButton::clicked, this, &LoginWindow::onSwitchToLogin);
}

LoginWindow::~LoginWindow() {
    delete ui;
}

void LoginWindow::onLoginClicked() {
    QString u = ui->loginUsernameEdit->text().trimmed();
    QString p = ui->loginPasswordEdit->text();

    if (u.isEmpty() || p.isEmpty()) {
        ui->loginStatusLabel->setStyleSheet("color: #e74c3c;");
        ui->loginStatusLabel->setText("Please fill in all fields.");
        return;
    }

    int userId = -1;
    if (DatabaseManager::instance().loginUser(u, p, userId)) {
        ui->loginStatusLabel->setText("");
        ui->loginUsernameEdit->clear();
        ui->loginPasswordEdit->clear();
        emit loginSuccess(User(userId, u));
    } else {
        ui->loginStatusLabel->setStyleSheet("color: #e74c3c;");
        ui->loginStatusLabel->setText(DatabaseManager::instance().lastError());
    }
}

void LoginWindow::onRegisterClicked() {
    QString u  = ui->regUsernameEdit->text().trimmed();
    QString p  = ui->regPasswordEdit->text();
    QString p2 = ui->regConfirmEdit->text();

    if (u.isEmpty() || p.isEmpty() || p2.isEmpty()) {
        ui->regStatusLabel->setStyleSheet("color: #e74c3c;");
        ui->regStatusLabel->setText("Please fill in all fields.");
        return;
    }
    if (u.length() < 3) {
        ui->regStatusLabel->setStyleSheet("color: #e74c3c;");
        ui->regStatusLabel->setText("Username must be at least 3 characters.");
        return;
    }
    if (p.length() < 6) {
        ui->regStatusLabel->setStyleSheet("color: #e74c3c;");
        ui->regStatusLabel->setText("Password must be at least 6 characters.");
        return;
    }
    if (p != p2) {
        ui->regStatusLabel->setStyleSheet("color: #e74c3c;");
        ui->regStatusLabel->setText("Passwords do not match.");
        return;
    }

    if (DatabaseManager::instance().registerUser(u, p)) {
        ui->regStatusLabel->setStyleSheet("color: #27ae60;");
        ui->regStatusLabel->setText("Account created! You can now sign in.");
        ui->regUsernameEdit->clear();
        ui->regPasswordEdit->clear();
        ui->regConfirmEdit->clear();
    } else {
        ui->regStatusLabel->setStyleSheet("color: #e74c3c;");
        ui->regStatusLabel->setText(DatabaseManager::instance().lastError());
    }
}

void LoginWindow::onSwitchToRegister() {
    ui->loginStatusLabel->setText("");
    ui->stackedWidget->setCurrentIndex(1);
}

void LoginWindow::onSwitchToLogin() {
    ui->regStatusLabel->setText("");
    ui->stackedWidget->setCurrentIndex(0);
}