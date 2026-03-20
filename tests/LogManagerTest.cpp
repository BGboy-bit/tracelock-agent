// 

#include <QTemporaryDir>
#include <gtest/gtest.h>

#include "log_manager/LogManager.h"

TEST(LogManagerTest, AppendAndQueryLogsWorkCorrectly)
{
    dlp_client::CLogManager logManager;

    dlp_client::SLogRecord firstLogRecord;
    firstLogRecord.filePath = QStringLiteral("C:/a.txt");
    firstLogRecord.ruleId = QStringLiteral("rule_1");
    firstLogRecord.ruleName = QStringLiteral("机密关键字");
    firstLogRecord.matchedText = QStringLiteral("机密");

    dlp_client::SLogRecord secondLogRecord;
    secondLogRecord.filePath = QStringLiteral("C:/b.txt");
    secondLogRecord.ruleId = QStringLiteral("rule_2");
    secondLogRecord.ruleName = QStringLiteral("手机号");
    secondLogRecord.matchedText = QStringLiteral("13800138000");

    logManager.AppendLog(firstLogRecord);
    logManager.AppendLog(secondLogRecord);

    EXPECT_EQ(logManager.Count(), 2);
    EXPECT_EQ(logManager.QueryLogs(QStringLiteral("机密"), QString()).size(), 1);
    EXPECT_EQ(logManager.QueryLogs(QString(), QStringLiteral("rule_2")).size(), 1);

    logManager.Clear();
    EXPECT_EQ(logManager.Count(), 0);
}

TEST(LogManagerTest, SaveAndLoadRoundTripKeepsData)
{
    QTemporaryDir temporaryDir;
    ASSERT_TRUE(temporaryDir.isValid());

    dlp_client::CLogManager sourceLogManager;
    dlp_client::SLogRecord logRecord;
    logRecord.filePath = QStringLiteral("C:/demo.txt");
    logRecord.ruleId = QStringLiteral("rule_demo");
    logRecord.ruleName = QStringLiteral("演示规则");
    logRecord.matchedText = QStringLiteral("demo");
    sourceLogManager.AppendLog(logRecord);

    const QString filePath = temporaryDir.path() + QStringLiteral("/logs.json");
    ASSERT_TRUE(sourceLogManager.SaveToFile(filePath));

    dlp_client::CLogManager targetLogManager;
    ASSERT_TRUE(targetLogManager.LoadFromFile(filePath));
    ASSERT_EQ(targetLogManager.Count(), 1);
    EXPECT_EQ(targetLogManager.AllLogs().front().ruleId, QStringLiteral("rule_demo"));
}
