// 

#include <QCoreApplication>
#include <QtGlobal>
#include <gtest/gtest.h>

#include "common/Types.h"

int main(int argc, char** argv)
{
    QCoreApplication coreApplication(argc, argv);
    Q_UNUSED(coreApplication);

    qRegisterMetaType<dlp_client::RiskLevel>("dlp_client::RiskLevel");
    qRegisterMetaType<dlp_client::FileChangeType>("dlp_client::FileChangeType");
    qRegisterMetaType<dlp_client::SRuleDefinition>("dlp_client::SRuleDefinition");
    qRegisterMetaType<dlp_client::SRuleMatch>("dlp_client::SRuleMatch");
    qRegisterMetaType<dlp_client::SDetectionResult>("dlp_client::SDetectionResult");
    qRegisterMetaType<dlp_client::SLogRecord>("dlp_client::SLogRecord");
    qRegisterMetaType<QVector<dlp_client::SRuleDefinition>>("QVector<dlp_client::SRuleDefinition>");
    qRegisterMetaType<QVector<dlp_client::SRuleMatch>>("QVector<dlp_client::SRuleMatch>");
    qRegisterMetaType<QVector<dlp_client::SLogRecord>>("QVector<dlp_client::SLogRecord>");

    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
