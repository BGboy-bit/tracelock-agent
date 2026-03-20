// 

#include <QFile>
#include <QTemporaryDir>
#include <gtest/gtest.h>

#include "detection_service/DetectionService.h"

TEST(DetectionServiceTest, DetectFileReturnsMatchedRules)
{
    QTemporaryDir temporaryDir;
    ASSERT_TRUE(temporaryDir.isValid());

    const QString filePath = temporaryDir.path() + QStringLiteral("/Data.txt");
    QFile file(filePath);
    ASSERT_TRUE(file.open(QIODevice::WriteOnly | QIODevice::Text));
    file.write("The content is confidential.");
    file.close();

    dlp_client::SRuleDefinition ruleDefinition;
    ruleDefinition.id = QStringLiteral("rule_confidential");
    ruleDefinition.name = QStringLiteral("机密关键字");
    ruleDefinition.pattern = QStringLiteral("confidential");
    ruleDefinition.riskLevel = dlp_client::RiskLevel::kHigh;

    dlp_client::CDetectionService detectionService;
    detectionService.SetRules({ruleDefinition});

    const dlp_client::SDetectionResult detectionResult = detectionService.DetectFile(filePath);

    EXPECT_EQ(detectionService.Rules().size(), 1);
    EXPECT_TRUE(detectionResult.hasSensitiveContent);
    ASSERT_EQ(detectionResult.ruleMatches.size(), 1);
    EXPECT_EQ(detectionResult.ruleMatches.front().ruleId, QStringLiteral("rule_confidential"));
}

TEST(DetectionServiceTest, BuildLogRecordsConvertsMatchesToLogs)
{
    dlp_client::SDetectionResult detectionResult;
    detectionResult.filePath = QStringLiteral("C:/demo.txt");
    detectionResult.hasSensitiveContent = true;

    dlp_client::SRuleMatch ruleMatch;
    ruleMatch.ruleId = QStringLiteral("rule_1");
    ruleMatch.ruleName = QStringLiteral("测试规则");
    ruleMatch.matchedText = QStringLiteral("secret");
    ruleMatch.riskLevel = dlp_client::RiskLevel::kMedium;
    detectionResult.ruleMatches.push_back(ruleMatch);

    dlp_client::CDetectionService detectionService;
    const QVector<dlp_client::SLogRecord> logRecords = detectionService.BuildLogRecords(
        detectionResult,
        QStringLiteral("client-01"));

    ASSERT_EQ(logRecords.size(), 1);
    EXPECT_EQ(logRecords.front().clientId, QStringLiteral("client-01"));
    EXPECT_EQ(logRecords.front().ruleName, QStringLiteral("测试规则"));
}
