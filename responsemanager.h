#pragma once
#include <QString>
#include <QMap>
#include <QList>

class ResponseManager {
public:
    ResponseManager();

    void addResponse(const QString& keyword, const QString& response);
    QString findResponse(const QString& input) const;
    bool hasKeyword(const QString& keyword) const;

private:
    void loadDefaults();


    QMap<QString, QString> m_responses;
    QList<QString> m_keywordOrder;
};