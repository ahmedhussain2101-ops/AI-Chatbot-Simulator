#pragma once
#include <QWidget>
#include "user.h"


namespace Ui { class LoginWindow; }

class LoginWindow : public QWidget {
    Q_OBJECT

public:
    explicit LoginWindow(QWidget* parent = nullptr);
    ~LoginWindow();

signals:
    void loginSuccess(User user);

private slots:
    void onLoginClicked();
    void onRegisterClicked();
    void onSwitchToRegister();
    void onSwitchToLogin();

private:
    Ui::LoginWindow* ui;
};