/*******************************************************************************
 * 
 *
 * @file ApiClient.h
 * @brief 定义客户端网络访问封装。
 *
 * @version 0.0.1
 * @author junzhe.zhu
 * @email
 * @date 2026-03-20
 *
 *******************************************************************************/

#ifndef QT_CLIENT_API_CLIENT_API_CLIENT_H
#define QT_CLIENT_API_CLIENT_API_CLIENT_H

#include <QJsonDocument>
#include <QObject>
#include <QString>
#include <QUrl>
#include <QVector>

#include "common/Types.h"

class QNetworkAccessManager;
class QNetworkReply;

namespace dlp_client
{
/**
 * @class CApiClient
 * @brief 负责与管理端进行规则与日志交互。
 */
class CApiClient : public QObject
{
    Q_OBJECT

public:
    explicit CApiClient(QObject* parent = nullptr);

    /**
     * @brief 设置服务端地址。
     *
     * @param[in] baseUrl 服务端基地址。
     */
    void SetBaseUrl(const QString& baseUrl);

    /**
     * @brief 返回服务端地址。
     *
     * @return 当前服务端地址。
     */
    QString BaseUrl() const;

    /**
     * @brief 构造接口地址。
     *
     * @param[in] relativePath 相对路径。
     * @return 完整 URL。
     */
    QUrl BuildEndpoint(const QString& relativePath) const;

    /**
     * @brief 构造规则请求负载。
     *
     * @param[in] clientId 客户端标识。
     * @return JSON 文档。
     */
    QJsonDocument BuildRuleRequestPayload(const QString& clientId) const;

    /**
     * @brief 构造日志上传负载。
     *
     * @param[in] logRecords 日志列表。
     * @return JSON 文档。
     */
    QJsonDocument BuildLogUploadPayload(const QVector<SLogRecord>& logRecords) const;

    /**
     * @brief 拉取规则。
     *
     * @param[in] clientId 客户端标识。
     */
    void FetchRules(const QString& clientId);

    /**
     * @brief 上传日志。
     *
     * @param[in] logRecords 日志列表。
     */
    void UploadLogs(const QVector<SLogRecord>& logRecords);

signals:
    void rulesFetched(const QVector<SRuleDefinition>& ruleDefinitions);
    void logsUploaded();
    void requestFailed(const QString& errorMessage);

private:
    QNetworkAccessManager* m_networkAccessManager; ///< 网络访问管理器。
    QString m_baseUrl{QStringLiteral("http://127.0.0.1:5000")}; ///< 服务端地址。
};
} // namespace dlp_client

#endif // QT_CLIENT_API_CLIENT_API_CLIENT_H
