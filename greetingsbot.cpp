#include "greetingsbot.h"

GreetingBot::GreetingBot() : Chatbot("GreetingBot") {}

QString GreetingBot::getReply(const QString& input) {
    QString norm = normalizeInput(input);

    QString reply = greetingReply(norm);
    if (!reply.isEmpty()) return reply;

    reply = moodReply(norm);
    if (!reply.isEmpty()) return reply;

    reply = farewellReply(norm);
    if (!reply.isEmpty()) return reply;

    reply = nameReply(norm);
    if (!reply.isEmpty()) return reply;

    return "I'm GreetingBot — I specialise in greetings and small talk! "
           "Try saying hello, asking how I am, or asking my name. "
           "Switch to FAQBot for programming questions.";
}

QString GreetingBot::greetingReply(const QString& input) const {
    if (input.contains("hello") || input.contains("hi") ||
        input.contains("hey")   || input.contains("greetings") ||
        input.contains("salaam") || input.contains("assalam"))
        return "Hello there! Great to see you. How can I brighten your day?";

    if (input.contains("good morning"))
        return "Good morning! Hope you have a productive day ahead!";

    if (input.contains("good afternoon"))
        return "Good afternoon! Hope your day is going well so far!";

    if (input.contains("good evening"))
        return "Good evening! Time to relax after a long day?";

    if (input.contains("good night"))
        return "Good night! Sweet dreams and rest well!";

    return "";
}

QString GreetingBot::moodReply(const QString& input) const {
    if (input.contains("how are you") || input.contains("how r u") ||
        input.contains("how do you do") || input.contains("how are u"))
        return "I'm doing fantastic, thank you for asking! I'm a bot, "
               "so I'm always at 100%  How are you doing?";

    if (input.contains("i am fine") || input.contains("i'm fine") ||
        input.contains("doing well") || input.contains("i am good"))
        return "That's wonderful to hear! Glad you're doing well.";

    if (input.contains("i am sad") || input.contains("i'm sad") ||
        input.contains("not good") || input.contains("feeling bad"))
        return "I'm sorry to hear that. Remember: every problem has a solution, "
               "especially in programming! Take a deep breath — things will get better.";

    if (input.contains("tired") || input.contains("exhausted"))
        return "Sounds like you need a break! Rest is important. "
               "Come back refreshed and ready to code!";

    return "";
}

QString GreetingBot::farewellReply(const QString& input) const {
    if (input.contains("bye") || input.contains("goodbye") ||
        input.contains("see you") || input.contains("later") ||
        input.contains("take care") || input.contains("khuda hafiz"))
        return "Goodbye! It was great chatting with you. See you next time!";

    if (input.contains("thanks") || input.contains("thank you") || input.contains("shukriya"))
        return "You're most welcome! Anytime. That's what I'm here for!";

    return "";
}

QString GreetingBot::nameReply(const QString& input) const {
    if (input.contains("your name") || input.contains("who are you") ||
        input.contains("what are you"))
        return "I'm GreetingBot, your friendly conversational assistant! "
               "I'm part of the AI Chatbot Simulator built with C++ and Qt.";

    if (input.contains("my name is") || input.contains("i am ")) {
        int idx = input.indexOf("my name is");
        if (idx != -1) {
            QString name = input.mid(idx + 10).trimmed();
            if (!name.isEmpty())
                return QString("Nice to meet you, %1! What a lovely name!").arg(name);
        }
        return "Nice to meet you! How can I help you today?";
    }

    return "";
}