// 

#include <QHostAddress>
#include <QJsonObject>
#include <QSignalSpy>
#include <QTcpServer>
#include <QTcpSocket>
#include <gtest/gtest.h>

#include "api_client/ApiClient.h"

namespace
{
class CTestHttpServer : public QObject
{
public:
    explicit CTestHttpServer(QObject* parent = nullptr)
        : QObject(parent)
    {
        connect(&m_tcpServer, &QTcpServer::newConnection, this, [this]() {
            while (m_tcpServer.hasPendingConnections())
            {
                QTcpSocket* tcpSocket = m_tcpServer.nextPendingConnection();

                connect(tcpSocket, &QTcpSocket::readyRead, tcpSocket, [tcpSocket]() {
                    const QByteArray requestData = tcpSocket->readAll();

                    if (!requestData.contains("\r\n\r\n"))
                    {
                        return;
                    }

                    QByteArray responseBody;
                    QByteArray statusLine = QByteArrayLiteral("HTTP/1.1 200 OK\r\n");

                    if (requestData.startsWith("GET /api/rules"))
                    {
                        responseBody = QByteArrayLiteral(
                            R"({"rules":[{"id":"rule_confidential","name":"Confidential Rule","pattern":"confidential","riskLevel":"high"}]})");
                    }
                    else if (requestData.startsWith("POST /api/logs"))
                    {
                        responseBody = QByteArrayLiteral(R"({"success":true})");
                    }
                    else
                    {
                        statusLine = QByteArrayLiteral("HTTP/1.1 404 Not Found\r\n");
                        responseBody = QByteArrayLiteral(R"({"error":"not found"})");
                    }

                    QByteArray responseData = statusLine;
                    responseData += QByteArrayLiteral("Content-Type: application/json\r\n");
                    responseData += QByteArrayLiteral("Content-Length: ") + QByteArray::number(responseBody.size()) + QByteArrayLiteral("\r\n");
                    responseData += QByteArrayLiteral("Connection: close\r\n\r\n");
                    responseData += responseBody;

                    tcpSocket->write(responseData);
                    tcpSocket->disconnectFromHost();
                });
            }
        });
    }

    bool Start()
    {
        return m_tcpServer.listen(QHostAddress::LocalHost, 0);
    }

    quint16 Port() const
    {
        return m_tcpServer.serverPort();
    }

private:
    QTcpServer m_tcpServer;
};
} // namespace

TEST(ApiClientTest, BuildEndpointNormalizesSlashes)
{
    dlp_client::CApiClient apiClient;
    apiClient.SetBaseUrl(QStringLiteral("http://127.0.0.1:5000/"));

    EXPECT_EQ(apiClient.BaseUrl(), QStringLiteral("http://127.0.0.1:5000"));
    EXPECT_EQ(apiClient.BuildEndpoint(QStringLiteral("api/rules")).toString(),
              QStringLiteral("http://127.0.0.1:5000/api/rules"));
    EXPECT_FALSE(apiClient.BuildRuleRequestPayload(QStringLiteral("client-a")).isNull());
}

TEST(ApiClientTest, FetchRulesEmitsRulesFetched)
{
    CTestHttpServer testHttpServer;
    ASSERT_TRUE(testHttpServer.Start());

    dlp_client::CApiClient apiClient;
    apiClient.SetBaseUrl(QStringLiteral("http://127.0.0.1:%1").arg(testHttpServer.Port()));

    QSignalSpy rulesSpy(&apiClient, &dlp_client::CApiClient::rulesFetched);
    QSignalSpy errorSpy(&apiClient, &dlp_client::CApiClient::requestFailed);

    apiClient.FetchRules(QStringLiteral("client-a"));

    ASSERT_TRUE(rulesSpy.wait(2000));
    EXPECT_EQ(errorSpy.count(), 0);

    const QList<QVariant> signalArguments = rulesSpy.takeFirst();
    const QVector<dlp_client::SRuleDefinition> ruleDefinitions =
        qvariant_cast<QVector<dlp_client::SRuleDefinition>>(signalArguments.at(0));

    ASSERT_EQ(ruleDefinitions.size(), 1);
    EXPECT_EQ(ruleDefinitions.front().id, QStringLiteral("rule_confidential"));
}

TEST(ApiClientTest, UploadLogsEmitsLogsUploaded)
{
    CTestHttpServer testHttpServer;
    ASSERT_TRUE(testHttpServer.Start());

    dlp_client::CApiClient apiClient;
    apiClient.SetBaseUrl(QStringLiteral("http://127.0.0.1:%1").arg(testHttpServer.Port()));

    dlp_client::SLogRecord logRecord;
    logRecord.filePath = QStringLiteral("C:/demo.txt");
    logRecord.ruleId = QStringLiteral("rule_1");
    logRecord.ruleName = QStringLiteral("Phone Rule");
    logRecord.matchedText = QStringLiteral("secret");

    QSignalSpy uploadSpy(&apiClient, &dlp_client::CApiClient::logsUploaded);
    QSignalSpy errorSpy(&apiClient, &dlp_client::CApiClient::requestFailed);

    apiClient.UploadLogs({logRecord});

    ASSERT_TRUE(uploadSpy.wait(2000));
    EXPECT_EQ(errorSpy.count(), 0);

    const QJsonDocument payloadDocument = apiClient.BuildLogUploadPayload({logRecord});
    EXPECT_TRUE(payloadDocument.object().contains(QStringLiteral("logs")));
}
