#include "detectionservice.h"

#include <QDate>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QSysInfo>

DetectionService::DetectionService(QObject *parent)
    : QObject(parent)
{
    m_clientId = createUuidString();
    m_hostName = QSysInfo::machineHostName();

    connect(&m_fileMonitor, &FileMonitor::fileDetected, this, &DetectionService::processFile);
    connect(&m_fileMonitor, &FileMonitor::monitorMessage, this, &DetectionService::message);
    connect(&m_apiClient, &ApiClient::rulesFetched, this, &DetectionService::onRulesFetched);
    connect(&m_apiClient, &ApiClient::logReported, this, &DetectionService::onLogReported);
    connect(&m_apiClient, &ApiClient::heartbeatFinished, this, [this](bool, const QString &text) {
        emit message(text);
    });
    connect(&m_apiClient, &ApiClient::infoMessage, this, &DetectionService::message);

    m_heartbeatTimer.setInterval(60000);
    connect(&m_heartbeatTimer, &QTimer::timeout, this, &DetectionService::sendHeartbeat);
}

void DetectionService::initialize(const QString &workspaceDir)
{
    m_workspaceDir = workspaceDir;
    const QString configDir = m_workspaceDir + "/config";
    const QString dataDir = m_workspaceDir + "/data";
    QDir().mkpath(configDir);
    QDir().mkpath(dataDir);

    m_rulesPath = configDir + "/rules.json";
    m_logsPath = dataDir + "/events.json";

    ensureDefaultRules();
    m_logManager.setFilePath(m_logsPath);

    QString error;
    m_logManager.load(&error);
    loadRules(&error);

    emit overviewUpdated();
    emit rulesUpdated();
    emit eventsUpdated();
}

QString DetectionService::workspaceDir() const
{
    return m_workspaceDir;
}

QString DetectionService::rulesPath() const
{
    return m_rulesPath;
}

QString DetectionService::logsPath() const
{
    return m_logsPath;
}

void DetectionService::setServerUrl(const QString &baseUrl)
{
    m_apiClient.setBaseUrl(baseUrl);
}

QString DetectionService::serverUrl() const
{
    return m_apiClient.baseUrl();
}

void DetectionService::setMonitoredDirectories(const QStringList &directories)
{
    m_fileMonitor.setDirectories(directories);
    emit overviewUpdated();
}

QStringList DetectionService::monitoredDirectories() const
{
    return m_fileMonitor.directories();
}

void DetectionService::setScanInterval(int milliseconds)
{
    m_fileMonitor.setScanInterval(milliseconds);
}

int DetectionService::scanInterval() const
{
    return m_fileMonitor.scanInterval();
}

void DetectionService::setSupportedExtensions(const QStringList &extensions)
{
    m_extractor.setSupportedExtensions(extensions);
}

QStringList DetectionService::supportedExtensions() const
{
    return m_extractor.supportedExtensions();
}

void DetectionService::setMaxReadBytes(int bytes)
{
    m_extractor.setMaxReadBytes(bytes);
}

int DetectionService::maxReadBytes() const
{
    return m_extractor.maxReadBytes();
}

void DetectionService::setAutoSync(bool enabled)
{
    m_autoSync = enabled;
    emit overviewUpdated();
}

bool DetectionService::autoSync() const
{
    return m_autoSync;
}

void DetectionService::setClientId(const QString &clientId)
{
    if (!clientId.trimmed().isEmpty()) {
        m_clientId = clientId.trimmed();
    }
    emit overviewUpdated();
}

QString DetectionService::clientId() const
{
    return m_clientId;
}

QString DetectionService::hostName() const
{
    return m_hostName;
}

bool DetectionService::loadRules(QString *error)
{
    const bool ok = m_ruleEngine.loadFromFile(m_rulesPath, error);
    if (ok) {
        emit rulesUpdated();
        emit overviewUpdated();
    }
    return ok;
}

bool DetectionService::saveRules(QString *error)
{
    const bool ok = m_ruleEngine.saveToFile(m_rulesPath, error);
    if (ok) {
        emit rulesUpdated();
        emit overviewUpdated();
    }
    return ok;
}

void DetectionService::setRules(const QVector<RuleItem> &rules)
{
    m_ruleEngine.setRules(rules);
    QString ignored;
    m_ruleEngine.saveToFile(m_rulesPath, &ignored);
    emit rulesUpdated();
    emit overviewUpdated();
}

QVector<RuleItem> DetectionService::rules() const
{
    return m_ruleEngine.rules();
}

QVector<DetectionEvent> DetectionService::events() const
{
    return m_logManager.events();
}

bool DetectionService::exportLogsCsv(const QString &filePath, QString *error) const
{
    return m_logManager.exportCsv(filePath, error);
}

int DetectionService::activeRuleCount() const
{
    return m_ruleEngine.activeRuleCount();
}

int DetectionService::eventCount() const
{
    return m_logManager.events().size();
}

int DetectionService::highSeverityCount() const
{
    int count = 0;
    for (const DetectionEvent &event : m_logManager.events()) {
        if (event.severity.compare("High", Qt::CaseInsensitive) == 0) {
            ++count;
        }
    }
    return count;
}

int DetectionService::todayEventCount() const
{
    const QString today = QDate::currentDate().toString(Qt::ISODate);
    int count = 0;
    for (const DetectionEvent &event : m_logManager.events()) {
        if (event.time.startsWith(today)) {
            ++count;
        }
    }
    return count;
}

bool DetectionService::isRunning() const
{
    return m_fileMonitor.isRunning();
}

void DetectionService::start()
{
    if (m_fileMonitor.directories().isEmpty()) {
        emit message(QStringLiteral("Please configure at least one monitored directory"));
        return;
    }

    m_fileMonitor.start();
    m_heartbeatTimer.start();
    emit stateChanged(true);
    emit overviewUpdated();
    sendHeartbeat();
}

void DetectionService::stop()
{
    m_fileMonitor.stop();
    m_heartbeatTimer.stop();
    emit stateChanged(false);
    emit overviewUpdated();
}

void DetectionService::manualScan()
{
    emit message(QStringLiteral("Manual full scan started"));
    m_fileMonitor.manualScan(true);
}

void DetectionService::pullRulesFromServer()
{
    m_apiClient.fetchRules();
}

void DetectionService::sendHeartbeat()
{
    QJsonObject payload;
    payload.insert("clientId", m_clientId);
    payload.insert("hostName", m_hostName);
    payload.insert("running", isRunning());
    payload.insert("ruleCount", activeRuleCount());
    payload.insert("eventCount", eventCount());
    payload.insert("lastSeen", QDateTime::currentDateTime().toString(Qt::ISODate));
    payload.insert("monitorDirs", QJsonArray::fromStringList(monitoredDirectories()));
    m_apiClient.heartbeat(payload);
}

void DetectionService::processFile(const QString &filePath)
{
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    const qint64 lastTime = m_recentProcessTimes.value(filePath, 0);
    if (now - lastTime < 600) {
        return;
    }
    m_recentProcessTimes.insert(filePath, now);

    QString error;
    const QString content = m_extractor.extract(filePath, &error);
    if (content.isEmpty()) {
        if (error != QStringLiteral("Unsupported file type")
            && error != QStringLiteral("Binary-like content is not supported in the initial version")
            && error != QStringLiteral("File content is empty")) {
            emit message(QStringLiteral("Skipped %1: %2").arg(QFileInfo(filePath).fileName(), error));
        }
        return;
    }

    const QVector<DetectionHit> hits = m_ruleEngine.match(content);
    if (hits.isEmpty()) {
        return;
    }

    for (const DetectionHit &hit : hits) {
        DetectionEvent event;
        event.id = createUuidString();
        event.time = QDateTime::currentDateTime().toString(Qt::ISODate);
        event.filePath = filePath;
        event.fileName = QFileInfo(filePath).fileName();
        event.ruleId = hit.ruleId;
        event.ruleName = hit.ruleName;
        event.severity = hit.severity;
        event.category = hit.category;
        event.matchedText = hit.matchedText;
        event.excerpt = hit.excerpt;
        event.action = m_autoSync ? QStringLiteral("Recorded and queued") : QStringLiteral("Recorded locally");
        event.clientId = m_clientId;
        event.hostName = m_hostName;
        event.reported = false;

        m_logManager.append(event);
        if (m_autoSync && !m_apiClient.baseUrl().isEmpty()) {
            m_apiClient.postLog(event);
        }
    }

    emit eventsUpdated();
    emit overviewUpdated();
    emit message(QStringLiteral("Sensitive content detected in %1").arg(QFileInfo(filePath).fileName()));
}

void DetectionService::onRulesFetched(const QJsonArray &array)
{
    QString error;
    if (!m_ruleEngine.loadFromArray(array, &error)) {
        emit message(QStringLiteral("Failed to apply server rules: %1").arg(error));
        return;
    }

    m_ruleEngine.saveToFile(m_rulesPath, &error);
    emit rulesUpdated();
    emit overviewUpdated();
    emit message(QStringLiteral("Rule set updated from server"));
}

void DetectionService::onLogReported(const QString &eventId, bool success, const QString &text)
{
    if (success) {
        m_logManager.markReported(eventId, true);
        emit eventsUpdated();
        emit overviewUpdated();
    }
    emit message(text);
}

void DetectionService::ensureDefaultRules()
{
    if (QFileInfo::exists(m_rulesPath)) {
        return;
    }

    QFile inFile(":/resources/default_rules.json");
    if (!inFile.open(QIODevice::ReadOnly)) {
        return;
    }

    QFile outFile(m_rulesPath);
    if (!outFile.open(QIODevice::WriteOnly)) {
        return;
    }

    outFile.write(inFile.readAll());
    outFile.close();
    inFile.close();
}
