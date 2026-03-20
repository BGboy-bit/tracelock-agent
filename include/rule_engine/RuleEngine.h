/*******************************************************************************
 * 
 *
 * @file RuleEngine.h
 * @brief 定义规则匹配引擎。
 *
 * @version 0.0.1
 * @author junzhe.zhu
 * @email
 * @date 2026-03-20
 *
 *******************************************************************************/

#ifndef QT_CLIENT_RULE_ENGINE_RULE_ENGINE_H
#define QT_CLIENT_RULE_ENGINE_RULE_ENGINE_H

#include <QRegularExpression>
#include <QString>
#include <QVector>

#include "common/Types.h"

namespace dlp_client
{
/**
 * @class CRuleEngine
 * @brief 负责对文本执行敏感规则匹配。
 */
class CRuleEngine
{
public:
    /**
     * @brief 对文本执行规则匹配。
     *
     * @param[in] text 待匹配文本。
     * @param[in] ruleDefinitions 规则列表。
     * @return 命中列表。
     */
    QVector<SRuleMatch> MatchText(const QString& text, const QVector<SRuleDefinition>& ruleDefinitions) const;

    /**
     * @brief 判断文本是否含有敏感内容。
     *
     * @param[in] text 待匹配文本。
     * @param[in] ruleDefinitions 规则列表。
     * @return 命中任意规则时返回 true。
     */
    bool HasSensitiveContent(const QString& text, const QVector<SRuleDefinition>& ruleDefinitions) const;

private:
    QRegularExpression BuildExpression(const SRuleDefinition& ruleDefinition) const;
};
} // namespace dlp_client

#endif // QT_CLIENT_RULE_ENGINE_RULE_ENGINE_H
