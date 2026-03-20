// 

#include <gtest/gtest.h>

#include "rule_engine/RuleParser.h"

TEST(RuleParserTest, ParseRulesReturnsRuleListFromObject)
{
    const QByteArray jsonData = R"({
        "rules": [
            {
                "id": "rule_confidential",
                "name": "Confidential Rule",
                "pattern": "confidential",
                "riskLevel": "high"
            }
        ]
    })";

    const dlp_client::CRuleParser ruleParser;
    QString errorMessage;
    const QVector<dlp_client::SRuleDefinition> ruleDefinitions = ruleParser.ParseRules(jsonData, errorMessage);

    ASSERT_TRUE(errorMessage.isEmpty());
    ASSERT_EQ(ruleDefinitions.size(), 1);
    EXPECT_EQ(ruleDefinitions.front().id, QStringLiteral("rule_confidential"));
    EXPECT_EQ(ruleDefinitions.front().riskLevel, dlp_client::RiskLevel::kHigh);
}

TEST(RuleParserTest, ParseRulesReturnsErrorWhenJsonIsInvalid)
{
    const QByteArray jsonData = R"({"rules": [)";
    const dlp_client::CRuleParser ruleParser;
    QString errorMessage;
    const QVector<dlp_client::SRuleDefinition> ruleDefinitions = ruleParser.ParseRules(jsonData, errorMessage);

    EXPECT_TRUE(ruleDefinitions.isEmpty());
    EXPECT_FALSE(errorMessage.isEmpty());
}

TEST(RuleParserTest, ParseRulesSkipsRulesWithoutPattern)
{
    const QByteArray jsonData = R"([
        {
            "id": "rule_0",
            "name": "Empty Pattern Rule",
            "pattern": ""
        },
        {
            "id": "rule_1",
            "name": "Phone Rule",
            "pattern": "1[3-9]\\d{9}"
        }
    ])";

    const dlp_client::CRuleParser ruleParser;
    QString errorMessage;
    const QVector<dlp_client::SRuleDefinition> ruleDefinitions = ruleParser.ParseRules(jsonData, errorMessage);

    ASSERT_TRUE(errorMessage.isEmpty());
    ASSERT_EQ(ruleDefinitions.size(), 1);
    EXPECT_EQ(ruleDefinitions.front().id, QStringLiteral("rule_1"));
}
