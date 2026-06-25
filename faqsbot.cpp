#include "faqsbot.h"

FAQBot::FAQBot() : Chatbot("FAQBot") {}

QString FAQBot::getReply(const QString& input) {
    QString norm = input.toLower().trimmed();

    // Handle greetings so the welcome message looks natural
    if (norm.contains("hello") || norm.contains("hi") || norm.contains("hey"))
        return "Hello! I'm FAQBot — your programming knowledge assistant. "
               "Ask me about OOP, C++, inheritance, polymorphism, Qt, SQL, "
               "vectors, smart pointers, or templates!";

    QString response = m_responseManager.findResponse(input);

    if (!response.isEmpty())
        return response;

    return "I don't have an answer for that yet. I specialise in programming topics — "
           "try asking about OOP, C++, inheritance, polymorphism, Qt, SQL, vectors, "
           "smart pointers, or templates!";
}