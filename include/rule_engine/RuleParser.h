/*******************************************************************************
 * 
 *
 * @file RuleParser.h
 * @brief 定义规则解析器。
 *
 * @version 0.0.1
 * @author junzhe.zhu
 * @email
 * @date 2026-03-20
 *
 *******************************************************************************/

#ifndef QT_CLIENT_RULE_ENGINE_RULE_PARSER_H
#define QT_CLIENT_RULE_ENGINE_RULE_PARSER_H

#include <QByteArray>
#include <QJsonDocument>
#include <QString>
#include <QVector>

#include "common/Types.h"

namespace dlp_client
{
/**
 * @class CRuleParser
 * @brief 负责解析 JSON 规则配置。
 */
class CRuleParser
{
public:
    /**
     * @brief 解析字节流中的规则配置。
     *
     * @param[in] jsonData JSON 字节流。
     * @param[out] errorMessage 错误信息。
     * @return 规则列表。
     */
    QVector<SRuleDefinition> ParseRules(const QByteArray& jsonData, QString& errorMessage) const;

    /**
     * @brief 解析 JSON 文档中的规则配置。
     *
     * @param[in] jsonDocument JSON 文档。
     * @param[out] errorMessage 错误信息。
     * @return 规则列表。
     */
    QVector<SRuleDefinition> ParseRules(const QJsonDocument& jsonDocument, QString& errorMessage) const;
};
} // namespace dlp_client

#endif // QT_CLIENT_RULE_ENGINE_RULE_PARSER_H
