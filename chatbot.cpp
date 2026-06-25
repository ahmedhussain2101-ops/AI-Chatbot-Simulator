#include "chatbot.h"

Chatbot::Chatbot(const QString& name) : m_name(name) {}

QString Chatbot::normalizeInput(const QString& input) const {
    return input.toLower().trimmed();
}