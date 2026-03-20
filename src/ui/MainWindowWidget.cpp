// 

#include "ui/MainWindowWidget.h"

#include <QAbstractItemView>
#include <QFile>
#include <QFileDialog>
#include <QGroupBox>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollBar>
#include <QSplitter>
#include <QStatusBar>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

#include "api_client/ApiClient.h"
#include "common/Constants.h"
#include "common/JsonUtils.h"
#include "common/StringUtils.h"
#include "detection_service/DetectionService.h"
#include "file_monitor/FileMonitor.h"
#include "log_manager/LogManager.h"
#include "rule_engine/RuleParser.h"

namespace dlp_client
{
CMainWindowWidget::CMainWindowWidget(QWidget* parent)
    : QMainWindow(parent),
      m_fileMonitor(new CFileMonitor(this)),
      m_detectionService(std::make_unique<CDetectionService>()),
      m_apiClient(new CApiClient(this)),
      m_logManager(std::make_unique<CLogManager>()),
      m_directoryListWidget(nullptr),
      m_ruleTableWidget(nullptr),
      m_logViewEdit(nullptr),
      m_serverBaseUrlLineEdit(nullptr)
{
    InitUI();
    InitConnections();
    LoadStyleSheet();

    QFile file(QStringLiteral(":/config/DefaultRules.json"));

    if (!file.open(QIODevice::ReadOnly))
    {
        AppendStatusMessage(tr("默认规则资源加载失败。"));
        return;
    }

    const CRuleParser ruleParser;
    QString errorMessage;
    const QVector<SRuleDefinition> ruleDefinitions = ruleParser.ParseRules(file.readAll(), errorMessage);

    if (!errorMessage.isEmpty() && ruleDefinitions.isEmpty())
    {
        AppendStatusMessage(tr("默认规则解析失败：%1").arg(errorMessage));
        return;
    }

    m_detectionService->SetRules(ruleDefinitions);
    RefreshRuleTable(ruleDefinitions);
    AppendStatusMessage(tr("已加载默认规则 %1 条。").arg(ruleDefinitions.size()));
}

CMainWindowWidget::~CMainWindowWidget() = default;

void CMainWindowWidget::onAddDirectoryClicked()
{
    const QString directoryPath = QFileDialog::getExistingDirectory(this, tr("选择监控目录"));

    if (directoryPath.trimmed().isEmpty())
    {
        return;
    }

    m_fileMonitor->AddDirectory(directoryPath);
    RefreshDirectoryList();
    AppendStatusMessage(tr("已添加监控目录：%1").arg(directoryPath));
}

void CMainWindowWidget::onRemoveDirectoryClicked()
{
    QListWidgetItem* currentItem = m_directoryListWidget->currentItem();

    if (currentItem == nullptr)
    {
        return;
    }

    const QString directoryPath = currentItem->text();
    m_fileMonitor->RemoveDirectory(directoryPath);
    RefreshDirectoryList();
    AppendStatusMessage(tr("已移除监控目录：%1").arg(directoryPath));
}

void CMainWindowWidget::onStartMonitorClicked()
{
    if (m_fileMonitor->MonitoredDirectories().isEmpty())
    {
        AppendStatusMessage(tr("请先添加至少一个监控目录。"));
        return;
    }

    m_fileMonitor->Start();
    AppendStatusMessage(tr("文件监控已启动。"));
}

void CMainWindowWidget::onStopMonitorClicked()
{
    m_fileMonitor->Stop();
    AppendStatusMessage(tr("文件监控已停止。"));
}

void CMainWindowWidget::onFetchRulesClicked()
{
    m_apiClient->SetBaseUrl(m_serverBaseUrlLineEdit->text());
    m_apiClient->FetchRules(kDefaultClientId);
    AppendStatusMessage(tr("正在从服务端拉取规则。"));
}

void CMainWindowWidget::onUploadLogsClicked()
{
    const QVector<SLogRecord> logRecords = m_logManager->AllLogs();

    if (logRecords.isEmpty())
    {
        AppendStatusMessage(tr("当前没有可上传的日志。"));
        return;
    }

    m_apiClient->SetBaseUrl(m_serverBaseUrlLineEdit->text());
    m_apiClient->UploadLogs(logRecords);
    AppendStatusMessage(tr("正在上传日志，共 %1 条。").arg(logRecords.size()));
}

void CMainWindowWidget::onFileDetected(const QString& filePath, dlp_client::FileChangeType fileChangeType)
{
    if (fileChangeType == FileChangeType::kRemoved)
    {
        AppendStatusMessage(tr("检测到文件删除：%1").arg(filePath));
        return;
    }

    const SDetectionResult detectionResult = m_detectionService->DetectFile(filePath);

    if (detectionResult.extractedText.isEmpty())
    {
        AppendStatusMessage(tr("已跳过不可解析或空内容文件：%1").arg(filePath));
        return;
    }

    if (!detectionResult.hasSensitiveContent)
    {
        AppendStatusMessage(tr("未发现敏感内容：%1").arg(filePath));
        return;
    }

    const QVector<SLogRecord> logRecords = m_detectionService->BuildLogRecords(detectionResult, kDefaultClientId);

    for (const SLogRecord& logRecord : logRecords)
    {
        m_logManager->AppendLog(logRecord);
    }

    RefreshLogView();
    AppendStatusMessage(tr("检测到敏感内容：%1，命中 %2 条。").arg(filePath).arg(logRecords.size()));
}

void CMainWindowWidget::onRulesFetched(const QVector<SRuleDefinition>& ruleDefinitions)
{
    m_detectionService->SetRules(ruleDefinitions);
    RefreshRuleTable(ruleDefinitions);
    AppendStatusMessage(tr("规则拉取成功，共 %1 条。").arg(ruleDefinitions.size()));
}

void CMainWindowWidget::onRequestFailed(const QString& errorMessage)
{
    AppendStatusMessage(tr("网络请求失败：%1").arg(errorMessage));
}

void CMainWindowWidget::InitUI()
{
    setWindowTitle(tr("敏感文件监控客户端"));
    resize(1280, 820);

    QWidget* centralWidget = new QWidget(this);
    centralWidget->setObjectName(QStringLiteral("CentralWidget"));
    setCentralWidget(centralWidget);

    auto* rootLayout = new QVBoxLayout(centralWidget);
    rootLayout->setContentsMargins(20, 20, 20, 20);
    rootLayout->setSpacing(16);

    auto* controlGroupBox = new QGroupBox(tr("连接与控制"), centralWidget);
    controlGroupBox->setObjectName(QStringLiteral("CardGroupBox"));
    auto* controlLayout = new QHBoxLayout(controlGroupBox);
    controlLayout->setContentsMargins(20, 20, 20, 20);
    controlLayout->setSpacing(12);

    auto* serverLabel = new QLabel(tr("服务端地址"), controlGroupBox);
    serverLabel->setTextFormat(Qt::PlainText);

    m_serverBaseUrlLineEdit = new QLineEdit(controlGroupBox);
    m_serverBaseUrlLineEdit->setMaxLength(256);
    m_serverBaseUrlLineEdit->setClearButtonEnabled(true);
    m_serverBaseUrlLineEdit->setText(kDefaultServerBaseUrl);

    auto* fetchRulesButton = new QPushButton(tr("拉取规则"), controlGroupBox);
    auto* startMonitorButton = new QPushButton(tr("开始监控"), controlGroupBox);
    auto* stopMonitorButton = new QPushButton(tr("停止监控"), controlGroupBox);
    auto* uploadLogsButton = new QPushButton(tr("上传当前日志"), controlGroupBox);

    controlLayout->addWidget(serverLabel);
    controlLayout->addWidget(m_serverBaseUrlLineEdit, 1);
    controlLayout->addWidget(fetchRulesButton);
    controlLayout->addWidget(startMonitorButton);
    controlLayout->addWidget(stopMonitorButton);
    controlLayout->addWidget(uploadLogsButton);

    rootLayout->addWidget(controlGroupBox);

    auto* contentSplitter = new QSplitter(Qt::Horizontal, centralWidget);

    auto* monitorGroupBox = new QGroupBox(tr("监控目录"), contentSplitter);
    monitorGroupBox->setObjectName(QStringLiteral("CardGroupBox"));
    auto* monitorLayout = new QVBoxLayout(monitorGroupBox);
    monitorLayout->setContentsMargins(20, 20, 20, 20);
    monitorLayout->setSpacing(16);

    m_directoryListWidget = new QListWidget(monitorGroupBox);
    monitorLayout->addWidget(m_directoryListWidget, 1);

    auto* directoryButtonLayout = new QHBoxLayout();
    directoryButtonLayout->setContentsMargins(0, 0, 0, 0);
    directoryButtonLayout->setSpacing(12);

    auto* addDirectoryButton = new QPushButton(tr("添加目录"), monitorGroupBox);
    auto* removeDirectoryButton = new QPushButton(tr("移除目录"), monitorGroupBox);

    directoryButtonLayout->addWidget(addDirectoryButton);
    directoryButtonLayout->addWidget(removeDirectoryButton);
    monitorLayout->addLayout(directoryButtonLayout);

    auto* rightPanelWidget = new QWidget(contentSplitter);
    auto* rightPanelLayout = new QVBoxLayout(rightPanelWidget);
    rightPanelLayout->setContentsMargins(0, 0, 0, 0);
    rightPanelLayout->setSpacing(16);

    auto* ruleGroupBox = new QGroupBox(tr("规则概览"), rightPanelWidget);
    ruleGroupBox->setObjectName(QStringLiteral("CardGroupBox"));
    auto* ruleLayout = new QVBoxLayout(ruleGroupBox);
    ruleLayout->setContentsMargins(20, 20, 20, 20);
    ruleLayout->setSpacing(16);

    m_ruleTableWidget = new QTableWidget(ruleGroupBox);
    m_ruleTableWidget->setColumnCount(5);
    m_ruleTableWidget->setHorizontalHeaderLabels({
        tr("规则ID"),
        tr("名称"),
        tr("表达式"),
        tr("等级"),
        tr("启用")
    });
    m_ruleTableWidget->horizontalHeader()->setStretchLastSection(true);
    m_ruleTableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_ruleTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_ruleTableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_ruleTableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ruleLayout->addWidget(m_ruleTableWidget);

    auto* logGroupBox = new QGroupBox(tr("检测日志"), rightPanelWidget);
    logGroupBox->setObjectName(QStringLiteral("CardGroupBox"));
    auto* logLayout = new QVBoxLayout(logGroupBox);
    logLayout->setContentsMargins(20, 20, 20, 20);
    logLayout->setSpacing(16);

    m_logViewEdit = new QPlainTextEdit(logGroupBox);
    m_logViewEdit->setReadOnly(true);
    logLayout->addWidget(m_logViewEdit);

    rightPanelLayout->addWidget(ruleGroupBox, 1);
    rightPanelLayout->addWidget(logGroupBox, 1);

    contentSplitter->setStretchFactor(0, 1);
    contentSplitter->setStretchFactor(1, 3);

    rootLayout->addWidget(contentSplitter, 1);

    statusBar()->showMessage(tr("客户端已就绪。"), 5000);

    connect(addDirectoryButton, &QPushButton::clicked, this, &CMainWindowWidget::onAddDirectoryClicked);
    connect(removeDirectoryButton, &QPushButton::clicked, this, &CMainWindowWidget::onRemoveDirectoryClicked);
    connect(fetchRulesButton, &QPushButton::clicked, this, &CMainWindowWidget::onFetchRulesClicked);
    connect(startMonitorButton, &QPushButton::clicked, this, &CMainWindowWidget::onStartMonitorClicked);
    connect(stopMonitorButton, &QPushButton::clicked, this, &CMainWindowWidget::onStopMonitorClicked);
    connect(uploadLogsButton, &QPushButton::clicked, this, &CMainWindowWidget::onUploadLogsClicked);
}

void CMainWindowWidget::InitConnections()
{
    connect(m_fileMonitor, &CFileMonitor::fileDetected, this, &CMainWindowWidget::onFileDetected);
    connect(m_apiClient, &CApiClient::rulesFetched, this, &CMainWindowWidget::onRulesFetched);
    connect(m_apiClient, &CApiClient::requestFailed, this, &CMainWindowWidget::onRequestFailed);
    connect(m_apiClient, &CApiClient::logsUploaded, this, [this]() {
        AppendStatusMessage(tr("日志上传完成。"));
    });
}

void CMainWindowWidget::LoadStyleSheet()
{
    QFile styleFile(QStringLiteral(":/styles/MainWindow.qss"));

    if (!styleFile.open(QIODevice::ReadOnly))
    {
        return;
    }

    setStyleSheet(QString::fromUtf8(styleFile.readAll()));
}

void CMainWindowWidget::RefreshDirectoryList()
{
    m_directoryListWidget->clear();
    m_directoryListWidget->addItems(m_fileMonitor->MonitoredDirectories());
}

void CMainWindowWidget::RefreshRuleTable(const QVector<SRuleDefinition>& ruleDefinitions)
{
    m_ruleTableWidget->setRowCount(ruleDefinitions.size());

    int rowIndex{0};

    for (const SRuleDefinition& ruleDefinition : ruleDefinitions)
    {
        m_ruleTableWidget->setItem(rowIndex, 0, new QTableWidgetItem(ruleDefinition.id));
        m_ruleTableWidget->setItem(rowIndex, 1, new QTableWidgetItem(ruleDefinition.name));
        m_ruleTableWidget->setItem(rowIndex, 2, new QTableWidgetItem(ruleDefinition.pattern));
        m_ruleTableWidget->setItem(rowIndex, 3, new QTableWidgetItem(CJsonUtils::RiskLevelToString(ruleDefinition.riskLevel)));
        m_ruleTableWidget->setItem(rowIndex, 4, new QTableWidgetItem(ruleDefinition.isEnabled ? tr("是") : tr("否")));
        ++rowIndex;
    }
}

void CMainWindowWidget::RefreshLogView()
{
    const QVector<SLogRecord> logRecords = m_logManager->AllLogs();
    QStringList lines;
    lines.reserve(logRecords.size());

    for (const SLogRecord& logRecord : logRecords)
    {
        const QString line = QStringLiteral("[%1] [%2] %3 | %4 | %5")
            .arg(logRecord.timestamp.toLocalTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss")))
            .arg(CJsonUtils::RiskLevelToString(logRecord.riskLevel).toUpper())
            .arg(logRecord.filePath)
            .arg(logRecord.ruleName)
            .arg(CStringUtils::ElideMiddle(logRecord.matchedText, kMaxPreviewTextLength));

        lines.push_back(line);
    }

    m_logViewEdit->setPlainText(lines.join(QLatin1Char('\n')));
    m_logViewEdit->verticalScrollBar()->setValue(m_logViewEdit->verticalScrollBar()->maximum());
}

void CMainWindowWidget::AppendStatusMessage(const QString& message)
{
    statusBar()->showMessage(message, 8000);
}
} // namespace dlp_client
