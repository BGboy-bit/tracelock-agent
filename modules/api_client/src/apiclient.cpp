#include "apiclient.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>

ApiClient::ApiClient(QObject *parent)
    : QObject(parent)
{
}

void ApiClient::setBaseUrl(const QString &baseUrl)
{
    m_baseUrl = baseUrl.trimmed();
    if (m_baseUrl.endsWith('/')) {
        m_baseUrl.chop(1);
    }
}

QString ApiClient::baseUrl() const
{
    return m_baseUrl;
}

void ApiClient::fetchRules()
{
    if (m_baseUrl.isEmpty()) {
        emit infoMessage(QStringLiteral("Server address is empty"));
        return;
    }

    QNetworkRequest request{QUrl(normalizedUrl("/api/rules"))};
    auto *reply = m_manager.get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        const bool ok = reply->error() == QNetworkReply::NoError;
        if (!ok) {
            emit infoMessage(QStringLiteral("Failed to fetch rules: %1").arg(reply->errorString()));
            reply->deleteLater();
            return;
        }

        const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        QJsonArray rules;
        if (doc.isObject()) {
            const QJsonObject obj = doc.object();
            if (obj.value("data").isArray()) {
                rules = obj.value("data").toArray();
            } else if (obj.value("rules").isArray()) {
                rules = obj.value("rules").toArray();
            }
        } else if (doc.isArray()) {
            rules = doc.array();
        }

        if (rules.isEmpty()) {
            emit infoMessage(QStringLiteral("No rules returned by the server"));
        } else {
            emit rulesFetched(rules);
            emit infoMessage(QStringLiteral("Fetched %1 rules from server").arg(rules.size()));
        }

        reply->deleteLater();
    });
}

void ApiClient::postLog(const DetectionEvent &event)
{
    if (m_baseUrl.isEmpty()) {
        emit logReported(event.id, false, QStringLiteral("Server address is empty"));
        return;
    }

    QNetworkRequest request{QUrl(normalizedUrl("/api/logs"))};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    const QByteArray body = QJsonDocument(eventToJson(event)).toJson(QJsonDocument::Compact);
    auto *reply = m_manager.post(request, body);

    connect(reply, &QNetworkReply::finished, this, [this, reply, eventId = event.id]() {
        const bool ok = reply->error() == QNetworkReply::NoError;
        const QString message = ok
                                    ? QStringLiteral("Log reported successfully")
                                    : QStringLiteral("Failed to report log: %1").arg(reply->errorString());
        emit logReported(eventId, ok, message);
        reply->deleteLater();
    });
}

void ApiClient::heartbeat(const QJsonObject &payload)
{
    if (m_baseUrl.isEmpty()) {
        emit heartbeatFinished(false, QStringLiteral("Server address is empty"));
        return;
    }

    QNetworkRequest request{QUrl(normalizedUrl("/api/clients/heartbeat"))};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    auto *reply = m_manager.post(request, QJsonDocument(payload).toJson(QJsonDocument::Compact));
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        const bool ok = reply->error() == QNetworkReply::NoError;
        const QString message = ok
                                    ? QStringLiteral("Heartbeat sent successfully")
                                    : QStringLiteral("Failed to send heartbeat: %1").arg(reply->errorString());
        emit heartbeatFinished(ok, message);
        reply->deleteLater();
    });
}

QString ApiClient::normalizedUrl(const QString &endpoint) const
{
    if (endpoint.startsWith('/')) {
        return m_baseUrl + endpoint;
    }
    return m_baseUrl + '/' + endpoint;
}
