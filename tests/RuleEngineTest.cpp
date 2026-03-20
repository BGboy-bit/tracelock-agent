// 

#include <gtest/gtest.h>

#include "rule_engine/RuleEngine.h"

TEST(RuleEngineTest, MatchTextSupportsCaseInsensitiveMatch)
{
    dlp_client::SRuleDefinition ruleDefinition;
    ruleDefinition.id = QStringLiteral("rule_confidential");
    ruleDefinition.name = QStringLiteral("机密关键字");
    ruleDefinition.pattern = QStringLiteral("confidential");
    ruleDefinition.isCaseSensitive = false;
    ruleDefinition.riskLevel = dlp_client::RiskLevel::kHigh;

    const dlp_client::CRuleEngine ruleEngine;
    const QVector<dlp_client::SRuleMatch> ruleMatches = ruleEngine.MatchText(
        QStringLiteral("This file is CONFIDENTIAL."),
        {ruleDefinition});

    ASSERT_EQ(ruleMatches.size(), 1);
    EXPECT_EQ(ruleMatches.front().matchedText, QStringLiteral("CONFIDENTIAL"));
    EXPECT_EQ(ruleMatches.front().riskLevel, dlp_client::RiskLevel::kHigh);
}

TEST(RuleEngineTest, MatchTextSupportsWholeWordConstraint)
{
    dlp_client::SRuleDefinition ruleDefinition;
    ruleDefinition.id = QStringLiteral("rule_phone");
    ruleDefinition.name = QStringLiteral("手机号");
    ruleDefinition.pattern = QStringLiteral("123");
    ruleDefinition.isWholeWord = true;

    const dlp_client::CRuleEngine ruleEngine;

    EXPECT_TRUE(ruleEngine.MatchText(QStringLiteral("A 123 B"), {ruleDefinition}).size() == 1);
    EXPECT_TRUE(ruleEngine.MatchText(QStringLiteral("A123B"), {ruleDefinition}).isEmpty());
}

TEST(RuleEngineTest, DisabledRulesAreIgnored)
{
    dlp_client::SRuleDefinition ruleDefinition;
    ruleDefinition.id = QStringLiteral("rule_disabled");
    ruleDefinition.name = QStringLiteral("禁用规则");
    ruleDefinition.pattern = QStringLiteral("secret");
    ruleDefinition.isEnabled = false;

    const dlp_client::CRuleEngine ruleEngine;
    EXPECT_FALSE(ruleEngine.HasSensitiveContent(QStringLiteral("secret"), {ruleDefinition}));
}

TEST(RuleEngineTest, MatchTextFindsMultipleMatches)
{
    dlp_client::SRuleDefinition ruleDefinition;
    ruleDefinition.id = QStringLiteral("rule_email");
    ruleDefinition.name = QStringLiteral("邮箱");
    ruleDefinition.pattern = QStringLiteral(R"([A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,})");

    const dlp_client::CRuleEngine ruleEngine;
    const QVector<dlp_client::SRuleMatch> ruleMatches = ruleEngine.MatchText(
        QStringLiteral("a@test.com b@test.com"),
        {ruleDefinition});

    ASSERT_EQ(ruleMatches.size(), 2);
    EXPECT_EQ(ruleMatches.front().matchedText, QStringLiteral("a@test.com"));
    EXPECT_EQ(ruleMatches.back().matchedText, QStringLiteral("b@test.com"));
}
