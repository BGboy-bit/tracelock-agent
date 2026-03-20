/*******************************************************************************
 * 
 *
 * @file Types.h
 * @brief 定义客户端公共数据类型。
 *
 * @version 0.0.1
 * @author junzhe.zhu
 * @email
 * @date 2026-03-20
 *
 *******************************************************************************/

#ifndef QT_CLIENT_COMMON_TYPES_H
#define QT_CLIENT_COMMON_TYPES_H

#include <QDateTime>
#include <QMetaType>
#include <QString>
#include <QStringList>
#include <QVector>

namespace dlp_client
{
/**
 * @brief 风险等级。
 */
enum class RiskLevel
{
    kInfo = 0,   ///< 信息级。
    kLow,        ///< 低风险。
    kMedium,     ///< 中风险。
    kHigh        ///< 高风险。
};

/**
 * @brief 文件变化类型。
 */
enum class FileChangeType
{
    kAdded = 0,  ///< 新增文件。
    kModified,   ///< 修改文件。
    kRemoved     ///< 删除文件。
};

/**
 * @brief 敏感规则定义。
 */
struct SRuleDefinition
{
    QString id;                  ///< 规则标识。
    QString name;                ///< 规则名称。
    QString description;         ///< 规则说明。
    QString pattern;             ///< 正则表达式。
    bool isEnabled{true};        ///< 是否启用。
    bool isCaseSensitive{false}; ///< 是否区分大小写。
    bool isWholeWord{false};     ///< 是否进行整词匹配。
    RiskLevel riskLevel{RiskLevel::kLow}; ///< 风险等级。
};

/**
 * @brief 单条规则命中结果。
 */
struct SRuleMatch
{
    QString ruleId;              ///< 规则标识。
    QString ruleName;            ///< 规则名称。
    QString matchedText;         ///< 命中文本。
    int startIndex{0};           ///< 命中起始位置。
    int length{0};               ///< 命中长度。
    RiskLevel riskLevel{RiskLevel::kLow}; ///< 风险等级。
};

/**
 * @brief 文件检测结果。
 */
struct SDetectionResult
{
    QString filePath;                 ///< 文件路径。
    bool hasSensitiveContent{false};  ///< 是否发现敏感内容。
    QString extractedText;            ///< 提取后的文本。
    QVector<SRuleMatch> ruleMatches;  ///< 命中详情。
};

/**
 * @brief 单条日志记录。
 */
struct SLogRecord
{
    QDateTime timestamp{QDateTime::currentDateTimeUtc()}; ///< 时间戳。
    QString filePath;                                     ///< 文件路径。
    QString ruleId;                                       ///< 规则标识。
    QString ruleName;                                     ///< 规则名称。
    QString matchedText;                                  ///< 命中文本。
    RiskLevel riskLevel{RiskLevel::kLow};                 ///< 风险等级。
    QString clientId;                                     ///< 客户端标识。
};

/**
 * @brief 客户端配置。
 */
struct SClientSettings
{
    QString clientId{QStringLiteral("qt-client-001")};                ///< 客户端标识。
    QString serverBaseUrl{QStringLiteral("http://127.0.0.1:5000")};   ///< 服务端地址。
    QStringList monitoredDirectories;                                 ///< 监控目录列表。
    int scanIntervalMs{3000};                                         ///< 扫描周期。
    bool isUploadEnabled{true};                                       ///< 是否允许上传日志。
};
} // namespace dlp_client

Q_DECLARE_METATYPE(dlp_client::RiskLevel)
Q_DECLARE_METATYPE(dlp_client::FileChangeType)
Q_DECLARE_METATYPE(dlp_client::SRuleDefinition)
Q_DECLARE_METATYPE(dlp_client::SRuleMatch)
Q_DECLARE_METATYPE(dlp_client::SDetectionResult)
Q_DECLARE_METATYPE(dlp_client::SLogRecord)
Q_DECLARE_METATYPE(QVector<dlp_client::SRuleDefinition>)
Q_DECLARE_METATYPE(QVector<dlp_client::SRuleMatch>)
Q_DECLARE_METATYPE(QVector<dlp_client::SLogRecord>)

#endif // QT_CLIENT_COMMON_TYPES_H
