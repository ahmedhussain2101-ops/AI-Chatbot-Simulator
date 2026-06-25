#pragma once
#include "chatbot.h"


class GreetingBot : public Chatbot {
public:
    GreetingBot();


    QString getReply(const QString& input) override;
    QString getBotType() const override { return "GreetingBot"; }

private:
    QString greetingReply(const QString& input) const;
    QString moodReply(const QString& input) const;
    QString farewellReply(const QString& input) const;
    QString nameReply(const QString& input) const;
};