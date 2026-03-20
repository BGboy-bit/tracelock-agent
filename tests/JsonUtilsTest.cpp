// 

#include <gtest/gtest.h>

#include "common/JsonUtils.h"

TEST(JsonUtilsTest, RiskLevelStringConversionIsBidirectional)
{
    EXPECT_EQ(dlp_client::CJsonUtils::RiskLevelToString(dlp_client::RiskLevel::kInfo), QStringLiteral("info"));
    EXPECT_EQ(dlp_client::CJsonUtils::RiskLevelFromString(QStringLiteral("medium")), dlp_client::RiskLevel::kMedium);
    EXPECT_EQ(dlp_client::CJsonUtils::RiskLevelFromString(QStringLiteral("HIGH")), dlp_client::RiskLevel::kHigh);
}

TEST(JsonUtilsTest, RuleDefinitionCanRoundTripThroughJson)
{
    dlp_client::SRuleDefinition ruleDefinition;
    ruleDefinition.id = QStringLiteral("rule_phone");
    ruleDefinition.name = QStringLiteral("手机号");
    ruleDefinition.description = QStringLiteral("测试规则");
    ruleDefinition.pattern = QStringLiteral("1[3-9]\\d{9}");
    ruleDefinition.isEnabled = true;
    ruleDefinition.isCaseSensitive = false;
    ruleDefinition.isWholeWord = true;
    ruleDefinition.riskLevel = dlp_client::RiskLevel::kMedium;

    const QJsonObject jsonObject = dlp_client::CJsonUtils::ToJsonObject(ruleDefinition);
    const dlp_client::SRuleDefinition convertedRuleDefinition = dlp_client::CJsonUtils::ToRuleDefinition(jsonObject);

    EXPECT_EQ(convertedRuleDefinition.id, ruleDefinition.id);
    EXPECT_EQ(convertedRuleDefinition.pattern, ruleDefinition.pattern);
    EXPECT_EQ(convertedRuleDefinition.riskLevel, dlp_client::RiskLevel::kMedium);
    EXPECT_TRUE(convertedRuleDefinition.isWholeWord);
}

TEST(JsonUtilsTest, LogRecordCanRoundTripThroughJson)
{
    dlp_client::SLogRecord logRecord;
    logRecord.filePath = QStringLiteral("C:/demo/test.txt");
    logRecord.ruleId = QStringLiteral("rule_1");
    logRecord.ruleName = QStringLiteral("机密关键字");
    logRecord.matchedText = QStringLiteral("机密");
    logRecord.clientId = QStringLiteral("client-01");
    logRecord.riskLevel = dlp_client::RiskLevel::kHigh;

    const QJsonObject jsonObject = dlp_client::CJsonUtils::ToJsonObject(logRecord);
    const dlp_client::SLogRecord convertedLogRecord = dlp_client::CJsonUtils::ToLogRecord(jsonObject);

    EXPECT_EQ(convertedLogRecord.filePath, logRecord.filePath);
    EXPECT_EQ(convertedLogRecord.ruleName, logRecord.ruleName);
    EXPECT_EQ(convertedLogRecord.clientId, logRecord.clientId);
    EXPECT_EQ(convertedLogRecord.riskLevel, dlp_client::RiskLevel::kHigh);
}
