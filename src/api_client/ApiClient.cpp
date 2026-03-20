// 

#include "api_client/ApiClient.h"

#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrlQuery>

#include "common/JsonUtils.h"
#include "rule_engine/RuleParser.h"

namespace dlp_client
{
CApiClient::CApiClient(QObject* parent)
    : QObject(parent),
      m_networkAccessManager(new QNetworkAccessManager(this))
{
}

void CApiClient::SetBaseUrl(const QString& baseUrl)
{
    QString normalizedBaseUrl = baseUrl.trimmed();

    while (normalizedBaseUrl.endsWith(QLatin1Char('/')))
    {
        normalizedBaseUrl.chop(1);
    }

    m_baseUrl = normalizedBaseUrl;
}

QString CApiClient::BaseUrl() const
{
    return m_baseUrl;
}

QUrl CApiClient::BuildEndpoint(const QString& relativePath) const
{
    QString normalizedPath = relativePath.trimmed();

    if (!normalizedPath.startsWith(QLatin1Char('/')))
    {
        normalizedPath.prepend(QLatin1Char('/'));
    }

    return QUrl(m_baseUrl + normalizedPath);
}

QJsonDocument CApiClient::BuildRuleRequestPayload(const QString& clientId) const
{
    QJsonObject rootObject;
    rootObject.insert(QStringLiteral("clientId"), clientId);
    return QJsonDocument(rootObject);
}

QJsonDocument CApiClient::BuildLogUploadPayload(const QVector<SLogRecord>& logRecords) const
{
    return CJsonUtils::BuildLogDocument(logRecords);
}

void CApiClient::FetchRules(const QString& clientId)
{
    QUrl endpoint = BuildEndpoint(QStringLiteral("/api/rules"));
    QUrlQuery urlQuery;
    urlQuery.addQueryItem(QStringLiteral("clientId"), clientId);
    endpoint.setQuery(urlQuery);

    QNetworkRequest networkRequest(endpoint);
    networkRequest.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));

    QNetworkReply* networkReply = m_networkAccessManager->get(networkRequest);

    connect(networkReply, &QNetworkReply::finished, this, [this, networkReply]() {
        const QByteArray responseData = networkReply->readAll();

        if (networkReply->error() != QNetworkReply::NoError)
        {
            emit requestFailed(networkReply->errorString());
            networkReply->deleteLater();
            return;
        }

        QString errorMessage;
        const CRuleParser ruleParser;
        const QVector<SRuleDefinition> ruleDefinitions = ruleParser.ParseRules(responseData, errorMessage);

        if (!errorMessage.isEmpty() && ruleDefinitions.isEmpty())
        {
            emit requestFailed(errorMessage);
            networkReply->deleteLater();
            return;
        }

        emit rulesFetched(ruleDefinitions);
        networkReply->deleteLater();
    });
}

void CApiClient::UploadLogs(const QVector<SLogRecord>& logRecords)
{
    if (logRecords.isEmpty())
    {
        emit logsUploaded();
        return;
    }

    const QNetworkRequest networkRequest(BuildEndpoint(QStringLiteral("/api/logs")));
    QNetworkRequest writableRequest(networkRequest);
    writableRequest.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));

    const QByteArray requestBody = BuildLogUploadPayload(logRecords).toJson(QJsonDocument::Compact);
    QNetworkReply* networkReply = m_networkAccessManager->post(writableRequest, requestBody);

    connect(networkReply, &QNetworkReply::finished, this, [this, networkReply]() {
        if (networkReply->error() != QNetworkReply::NoError)
        {
            emit requestFailed(networkReply->errorString());
            networkReply->deleteLater();
            return;
        }

        emit logsUploaded();
        networkReply->deleteLater();
    });
}
} // namespace dlp_client
