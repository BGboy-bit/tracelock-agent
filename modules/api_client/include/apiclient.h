#ifndef APICLIENT_H
#define APICLIENT_H

#include "types.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QObject>

class ApiClient : public QObject
{
    Q_OBJECT

public:
    explicit ApiClient(QObject *parent = nullptr);

    void setBaseUrl(const QString &baseUrl);
    QString baseUrl() const;

    void fetchRules();
    void postLog(const DetectionEvent &event);
    void heartbeat(const QJsonObject &payload);

signals:
    void rulesFetched(const QJsonArray &rules);
    void logReported(const QString &eventId, bool success, const QString &message);
    void heartbeatFinished(bool success, const QString &message);
    void infoMessage(const QString &message);

private:
    QString normalizedUrl(const QString &endpoint) const;

    QNetworkAccessManager m_manager;
    QString m_baseUrl;
};

#endif // APICLIENT_H
