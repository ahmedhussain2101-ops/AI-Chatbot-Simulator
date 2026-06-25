#pragma once
#include <QString>

// Abstraction: defines pure interface for all chatbot types
class Chatbot {
public:
    explicit Chatbot(const QString& name);
    virtual ~Chatbot() = default;

    // Pure virtual — must be overridden (Polymorphism entry point)
    virtual QString getReply(const QString& input) = 0;
    virtual QString getBotType() const = 0;

    QString getName() const { return m_name; }

protected:
    QString m_name;
    QString normalizeInput(const QString& input) const;
};