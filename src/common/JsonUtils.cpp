// 

#include "common/JsonUtils.h"

#include <QJsonArray>
#include <QString>

namespace dlp_client
{
QString CJsonUtils::RiskLevelToString(RiskLevel riskLevel)
{
    switch (riskLevel)
    {
    case RiskLevel::kInfo:
        return QStringLiteral("info");
    case RiskLevel::kLow:
        return QStringLiteral("low");
    case RiskLevel::kMedium:
        return QStringLiteral("medium");
    case RiskLevel::kHigh:
        return QStringLiteral("high");
    }

    return QStringLiteral("low");
}

RiskLevel CJsonUtils::RiskLevelFromString(const QString& riskLevelText)
{
    const QString normalizedText = riskLevelText.trimmed().toLower();

    if (normalizedText == QStringLiteral("info"))
    {
        return RiskLevel::kInfo;
    }

    if (normalizedText == QStringLiteral("medium"))
    {
        return RiskLevel::kMedium;
    }

    if (normalizedText == QStringLiteral("high"))
    {
        return RiskLevel::kHigh;
    }

    return RiskLevel::kLow;
}

QJsonObject CJsonUtils::ToJsonObject(const SRuleDefinition& ruleDefinition)
{
    QJsonObject jsonObject;
    jsonObject.insert(QStringLiteral("id"), ruleDefinition.id);
    jsonObject.insert(QStringLiteral("name"), ruleDefinition.name);
    jsonObject.insert(QStringLiteral("description"), ruleDefinition.description);
    jsonObject.insert(QStringLiteral("pattern"), ruleDefinition.pattern);
    jsonObject.insert(QStringLiteral("isEnabled"), ruleDefinition.isEnabled);
    jsonObject.insert(QStringLiteral("isCaseSensitive"), ruleDefinition.isCaseSensitive);
    jsonObject.insert(QStringLiteral("isWholeWord"), ruleDefinition.isWholeWord);
    jsonObject.insert(QStringLiteral("riskLevel"), RiskLevelToString(ruleDefinition.riskLevel));
    return jsonObject;
}

SRuleDefinition CJsonUtils::ToRuleDefinition(const QJsonObject& jsonObject)
{
    SRuleDefinition ruleDefinition;
    ruleDefinition.id = jsonObject.value(QStringLiteral("id")).toString();
    ruleDefinition.name = jsonObject.value(QStringLiteral("name")).toString();
    ruleDefinition.description = jsonObject.value(QStringLiteral("description")).toString();
    ruleDefinition.pattern = jsonObject.value(QStringLiteral("pattern")).toString();
    ruleDefinition.isEnabled = jsonObject.value(QStringLiteral("isEnabled")).toBool(true);
    ruleDefinition.isCaseSensitive = jsonObject.value(QStringLiteral("isCaseSensitive")).toBool(false);
    ruleDefinition.isWholeWord = jsonObject.value(QStringLiteral("isWholeWord")).toBool(false);
    ruleDefinition.riskLevel = RiskLevelFromString(jsonObject.value(QStringLiteral("riskLevel")).toString());
    return ruleDefinition;
}

QJsonObject CJsonUtils::ToJsonObject(const SLogRecord& logRecord)
{
    QJsonObject jsonObject;
    jsonObject.insert(QStringLiteral("timestamp"), logRecord.timestamp.toString(Qt::ISODate));
    jsonObject.insert(QStringLiteral("filePath"), logRecord.filePath);
    jsonObject.insert(QStringLiteral("ruleId"), logRecord.ruleId);
    jsonObject.insert(QStringLiteral("ruleName"), logRecord.ruleName);
    jsonObject.insert(QStringLiteral("matchedText"), logRecord.matchedText);
    jsonObject.insert(QStringLiteral("riskLevel"), RiskLevelToString(logRecord.riskLevel));
    jsonObject.insert(QStringLiteral("clientId"), logRecord.clientId);
    return jsonObject;
}

SLogRecord CJsonUtils::ToLogRecord(const QJsonObject& jsonObject)
{
    SLogRecord logRecord;
    logRecord.timestamp = QDateTime::fromString(jsonObject.value(QStringLiteral("timestamp")).toString(), Qt::ISODate);

    if (!logRecord.timestamp.isValid())
    {
        logRecord.timestamp = QDateTime::currentDateTimeUtc();
    }

    logRecord.filePath = jsonObject.value(QStringLiteral("filePath")).toString();
    logRecord.ruleId = jsonObject.value(QStringLiteral("ruleId")).toString();
    logRecord.ruleName = jsonObject.value(QStringLiteral("ruleName")).toString();
    logRecord.matchedText = jsonObject.value(QStringLiteral("matchedText")).toString();
    logRecord.riskLevel = RiskLevelFromString(jsonObject.value(QStringLiteral("riskLevel")).toString());
    logRecord.clientId = jsonObject.value(QStringLiteral("clientId")).toString();
    return logRecord;
}

QJsonDocument CJsonUtils::BuildRuleDocument(const QVector<SRuleDefinition>& ruleDefinitions)
{
    QJsonArray jsonArray;

    for (const SRuleDefinition& ruleDefinition : ruleDefinitions)
    {
        jsonArray.append(ToJsonObject(ruleDefinition));
    }

    QJsonObject rootObject;
    rootObject.insert(QStringLiteral("rules"), jsonArray);
    return QJsonDocument(rootObject);
}

QJsonDocument CJsonUtils::BuildLogDocument(const QVector<SLogRecord>& logRecords)
{
    QJsonArray jsonArray;

    for (const SLogRecord& logRecord : logRecords)
    {
        jsonArray.append(ToJsonObject(logRecord));
    }

    QJsonObject rootObject;
    rootObject.insert(QStringLiteral("logs"), jsonArray);
    return QJsonDocument(rootObject);
}
} // namespace dlp_client
