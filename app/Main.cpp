// 

#include <QApplication>
#include <QtGlobal>

#include "common/Types.h"
#include "ui/MainWindowWidget.h"

int main(int argc, char* argv[])
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
#endif

    QApplication application(argc, argv);
    application.setApplicationName(QStringLiteral("QtClient"));
    application.setOrganizationName(QStringLiteral("Semitronix"));

    qRegisterMetaType<dlp_client::RiskLevel>("dlp_client::RiskLevel");
    qRegisterMetaType<dlp_client::FileChangeType>("dlp_client::FileChangeType");
    qRegisterMetaType<dlp_client::SRuleDefinition>("dlp_client::SRuleDefinition");
    qRegisterMetaType<dlp_client::SRuleMatch>("dlp_client::SRuleMatch");
    qRegisterMetaType<dlp_client::SDetectionResult>("dlp_client::SDetectionResult");
    qRegisterMetaType<dlp_client::SLogRecord>("dlp_client::SLogRecord");
    qRegisterMetaType<QVector<dlp_client::SRuleDefinition>>("QVector<dlp_client::SRuleDefinition>");
    qRegisterMetaType<QVector<dlp_client::SRuleMatch>>("QVector<dlp_client::SRuleMatch>");
    qRegisterMetaType<QVector<dlp_client::SLogRecord>>("QVector<dlp_client::SLogRecord>");

    dlp_client::CMainWindowWidget mainWindowWidget;
    mainWindowWidget.show();

    return QApplication::exec();
}
