#pragma once
#include <QString>

class User {
public:
    User();
    User(int id, const QString& username);


    int     getId()       const { return m_id; }
    QString getUsername() const { return m_username; }
    bool    isLoggedIn()  const { return m_loggedIn; }


    void setId(int id)                  { m_id = id; }
    void setUsername(const QString& u)  { m_username = u; }
    void setLoggedIn(bool v)            { m_loggedIn = v; }

    void logout();

private:
    int     m_id;
    QString m_username;
    bool    m_loggedIn;
};