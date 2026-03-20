// 

#include "rule_engine/RuleParser.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonParseError>

#include "common/JsonUtils.h"

namespace dlp_client
{
QVector<SRuleDefinition> CRuleParser::ParseRules(const QByteArray& jsonData, QString& errorMessage) const
{
    errorMessage.clear();

    QJsonParseError jsonParseError;
    const QJsonDocument jsonDocument = QJsonDocument::fromJson(jsonData, &jsonParseError);

    if (jsonParseError.error != QJsonParseError::NoError)
    {
        errorMessage = jsonParseError.errorString();
        return {};
    }

    return ParseRules(jsonDocument, errorMessage);
}

QVector<SRuleDefinition> CRuleParser::ParseRules(const QJsonDocument& jsonDocument, QString& errorMessage) const
{
    errorMessage.clear();

    QJsonArray ruleArray;

    if (jsonDocument.isObject())
    {
        const QJsonObject rootObject = jsonDocument.object();

        if (!rootObject.value(QStringLiteral("rules")).isArray())
        {
            errorMessage = QStringLiteral("JSON 对象中缺少 rules 数组。");
            return {};
        }

        ruleArray = rootObject.value(QStringLiteral("rules")).toArray();
    }
    else if (jsonDocument.isArray())
    {
        ruleArray = jsonDocument.array();
    }
    else
    {
        errorMessage = QStringLiteral("不支持的 JSON 结构。");
        return {};
    }

    QVector<SRuleDefinition> ruleDefinitions;
    ruleDefinitions.reserve(ruleArray.size());

    int ruleIndex{0};

    for (const QJsonValue& jsonValue : ruleArray)
    {
        if (!jsonValue.isObject())
        {
            ++ruleIndex;
            continue;
        }

        SRuleDefinition ruleDefinition = CJsonUtils::ToRuleDefinition(jsonValue.toObject());

        if (ruleDefinition.id.trimmed().isEmpty())
        {
            ruleDefinition.id = QStringLiteral("rule_%1").arg(ruleIndex);
        }

        if (ruleDefinition.name.trimmed().isEmpty())
        {
            ruleDefinition.name = ruleDefinition.id;
        }

        if (ruleDefinition.pattern.trimmed().isEmpty())
        {
            ++ruleIndex;
            continue;
        }

        ruleDefinitions.push_back(ruleDefinition);
        ++ruleIndex;
    }

    return ruleDefinitions;
}
} // namespace dlp_client
