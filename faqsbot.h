#pragma once
#include "chatbot.h"
#include "responsemanager.h"

class FAQBot : public Chatbot {
public:
    FAQBot();


    QString getReply(const QString& input) override;
    QString getBotType() const override { return "FAQBot"; }

private:
    ResponseManager m_responseManager;
};