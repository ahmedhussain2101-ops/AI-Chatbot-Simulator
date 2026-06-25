#include "user.h"

User::User() : m_id(-1), m_username(""), m_loggedIn(false) {}

User::User(int id, const QString& username)
    : m_id(id), m_username(username), m_loggedIn(true) {}

void User::logout() {
    m_loggedIn = false;
    m_id = -1;
    m_username = "";
}