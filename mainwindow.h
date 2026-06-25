#pragma once
#include <QMainWindow>
#include "loginwindow.h"
#include "chatwindow.h"
#include "user.h"

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onLoginSuccess(User user);
    void onLogoutRequested();

private:
    void setupDatabase();

    Ui::MainWindow* ui;
    LoginWindow*    m_loginWindow;
    ChatWindow*     m_chatWindow;
};