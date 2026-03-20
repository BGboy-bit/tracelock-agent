/*******************************************************************************
 * 
 *
 * @file JsonUtils.h
 * @brief 定义 JSON 序列化与反序列化工具。
 *
 * @version 0.0.1
 * @author junzhe.zhu
 * @email
 * @date 2026-03-20
 *
 *******************************************************************************/

#ifndef QT_CLIENT_COMMON_JSON_UTILS_H
#define QT_CLIENT_COMMON_JSON_UTILS_H

#include <QJsonDocument>
#include <QJsonObject>
#include <QString>
#include <QVector>

#include "common/Types.h"

namespace dlp_client
{
/**
 * @class CJsonUtils
 * @brief 提供公共结构体的 JSON 转换能力。
 */
class CJsonUtils
{
public:
    /**
     * @brief 将风险等级转换为文本。
     *
     * @param[in] riskLevel 风险等级。
     * @return 风险等级字符串。
     */
    static QString RiskLevelToString(RiskLevel riskLevel);

    /**
     * @brief 将文本转换为风险等级。
     *
     * @param[in] riskLevelText 风险等级字符串。
     * @return 风险等级枚举值。
     */
    static RiskLevel RiskLevelFromString(const QString& riskLevelText);

    /**
     * @brief 将规则定义转换为 JSON 对象。
     *
     * @param[in] ruleDefinition 规则定义。
     * @return JSON 对象。
     */
    static QJsonObject ToJsonObject(const SRuleDefinition& ruleDefinition);

    /**
     * @brief 从 JSON 对象构造规则定义。
     *
     * @param[in] jsonObject JSON 对象。
     * @return 规则定义。
     */
    static SRuleDefinition ToRuleDefinition(const QJsonObject& jsonObject);

    /**
     * @brief 将日志记录转换为 JSON 对象。
     *
     * @param[in] logRecord 日志记录。
     * @return JSON 对象。
     */
    static QJsonObject ToJsonObject(const SLogRecord& logRecord);

    /**
     * @brief 从 JSON 对象构造日志记录。
     *
     * @param[in] jsonObject JSON 对象。
     * @return 日志记录。
     */
    static SLogRecord ToLogRecord(const QJsonObject& jsonObject);

    /**
     * @brief 将规则列表转换为 JSON 文档。
     *
     * @param[in] ruleDefinitions 规则列表。
     * @return JSON 文档。
     */
    static QJsonDocument BuildRuleDocument(const QVector<SRuleDefinition>& ruleDefinitions);

    /**
     * @brief 将日志列表转换为 JSON 文档。
     *
     * @param[in] logRecords 日志列表。
     * @return JSON 文档。
     */
    static QJsonDocument BuildLogDocument(const QVector<SLogRecord>& logRecords);
};
} // namespace dlp_client

#endif // QT_CLIENT_COMMON_JSON_UTILS_H
