#ifndef DETECTIONSERVICE_H
#define DETECTIONSERVICE_H

#include "apiclient.h"
#include "contentextractor.h"
#include "filemonitor.h"
#include "logmanager.h"
#include "ruleengine.h"

#include <QHash>
#include <QTimer>

class DetectionService : public QObject
{
    Q_OBJECT

public:
    explicit DetectionService(QObject *parent = nullptr);

    void initialize(const QString &workspaceDir);

    QString workspaceDir() const;
    QString rulesPath() const;
    QString logsPath() const;

    void setServerUrl(const QString &baseUrl);
    QString serverUrl() const;

    void setMonitoredDirectories(const QStringList &directories);
    QStringList monitoredDirectories() const;

    void setScanInterval(int milliseconds);
    int scanInterval() const;

    void setSupportedExtensions(const QStringList &extensions);
    QStringList supportedExtensions() const;

    void setMaxReadBytes(int bytes);
    int maxReadBytes() const;

    void setAutoSync(bool enabled);
    bool autoSync() const;

    void setClientId(const QString &clientId);
    QString clientId() const;
    QString hostName() const;

    bool loadRules(QString *error = nullptr);
    bool saveRules(QString *error = nullptr);
    void setRules(const QVector<RuleItem> &rules);

    QVector<RuleItem> rules() const;
    QVector<DetectionEvent> events() const;

    bool exportLogsCsv(const QString &filePath, QString *error = nullptr) const;

    int activeRuleCount() const;
    int eventCount() const;
    int highSeverityCount() const;
    int todayEventCount() const;

    bool isRunning() const;

public slots:
    void start();
    void stop();
    void manualScan();
    void pullRulesFromServer();
    void sendHeartbeat();

signals:
    void overviewUpdated();
    void rulesUpdated();
    void eventsUpdated();
    void stateChanged(bool running);
    void message(const QString &text);

private slots:
    void processFile(const QString &filePath);
    void onRulesFetched(const QJsonArray &array);
    void onLogReported(const QString &eventId, bool success, const QString &message);

private:
    void ensureDefaultRules();

    QString m_workspaceDir;
    QString m_rulesPath;
    QString m_logsPath;
    QString m_clientId;
    QString m_hostName;
    bool m_autoSync = true;

    FileMonitor m_fileMonitor;
    ContentExtractor m_extractor;
    RuleEngine m_ruleEngine;
    LogManager m_logManager;
    ApiClient m_apiClient;
    QTimer m_heartbeatTimer;
    QHash<QString, qint64> m_recentProcessTimes;
};

#endif // DETECTIONSERVICE_H
