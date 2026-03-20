#include "mainwindow.h"

#include <QColor>
#include <QCoreApplication>
#include <QDesktopServices>
#include <QDir>
#include <QFileDialog>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QRegularExpression>
#include <QStatusBar>
#include <QTableWidgetItem>
#include <QUrl>
#include <QVBoxLayout>

namespace {

QTableWidgetItem *readOnlyItem(const QString &text)
{
    auto *item = new QTableWidgetItem(text);
    item->setFlags(item->flags() & ~Qt::ItemIsEditable);
    return item;
}

void decorateSeverity(QTableWidgetItem *item, const QString &severity)
{
    const QString key = severity.toLower();
    if (key == "high" || key == QString::fromUtf8("高")) {
        item->setBackground(QColor("#fee2e2"));
        item->setForeground(QColor("#991b1b"));
    } else if (key == "medium" || key == QString::fromUtf8("中")) {
        item->setBackground(QColor("#fef3c7"));
        item->setForeground(QColor("#92400e"));
    } else {
        item->setBackground(QColor("#dcfce7"));
        item->setForeground(QColor("#166534"));
    }
}

QString safeRuleId(const QString &seed)
{
    QString id = seed.trimmed().toLower();
    id.replace(' ', '_');
    id.replace(QRegularExpression(QStringLiteral("[^a-z0-9_]+")), QStringLiteral("_"));
    while (id.contains("__")) {
        id.replace("__", "_");
    }
    id.remove(QRegularExpression(QStringLiteral("^_+|_+$")));
    return id.isEmpty() ? createUuidString() : id;
}

QString htmlEscape(const QString &text)
{
    return text.toHtmlEscaped();
}

}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_service(new DetectionService(this))
{
    setWindowTitle(QStringLiteral("Sensitive File Guardian"));
    resize(1420, 920);

    m_service->initialize(workspaceDir());
    m_settings = new QSettings(workspaceDir() + "/config/client.ini", QSettings::IniFormat, this);

    buildUi();
    setupConnections();
    loadSettings();
    applySettingsToService(false);
    updateRulesTable();
    updateLogsTable();
    updateOverview();
    updateTopStatus();

    m_navList->setCurrentRow(0);
    showMessage(QStringLiteral("Initial client prototype loaded"));
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    applySettingsToService(true);
    QMainWindow::closeEvent(event);
}

void MainWindow::buildUi()
{
    auto *central = new QWidget(this);
    auto *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    auto *sidebar = new QFrame;
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(220);

    auto *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(18, 24, 18, 18);
    sidebarLayout->setSpacing(12);

    auto *appTitle = new QLabel(QStringLiteral("内容识别 DLP"));
    appTitle->setObjectName("appTitle");
    auto *appSubtitle = new QLabel(QStringLiteral("Qt 初版客户端"));
    appSubtitle->setObjectName("appSubtitle");

    m_navList = new QListWidget;
    m_navList->setObjectName("navList");
    m_navList->addItem(QStringLiteral("系统总览"));
    m_navList->addItem(QStringLiteral("监控配置"));
    m_navList->addItem(QStringLiteral("规则管理"));
    m_navList->addItem(QStringLiteral("日志中心"));
    m_navList->addItem(QStringLiteral("系统信息"));
    m_navList->setSpacing(2);

    auto *sidebarNote = new QLabel(QStringLiteral("面向毕业设计原型演示，聚焦文件监控、内容提取、正则匹配、日志记录和规则联调。"));
    sidebarNote->setObjectName("sidebarNote");
    sidebarNote->setWordWrap(true);

    sidebarLayout->addWidget(appTitle);
    sidebarLayout->addWidget(appSubtitle);
    sidebarLayout->addSpacing(12);
    sidebarLayout->addWidget(m_navList, 1);
    sidebarLayout->addWidget(sidebarNote);

    auto *content = new QWidget;
    auto *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(22, 20, 22, 20);
    contentLayout->setSpacing(18);

    auto *topBar = new QFrame;
    topBar->setObjectName("topBar");
    auto *topBarLayout = new QHBoxLayout(topBar);
    topBarLayout->setContentsMargins(0, 0, 0, 0);

    auto *titleBox = new QVBoxLayout;
    auto *pageTitle = new QLabel(QStringLiteral("敏感文件监控客户端"));
    pageTitle->setObjectName("pageTitle");
    auto *pageHint = new QLabel(QStringLiteral("简约大气的初版界面，覆盖客户端检测与管理端联调的核心流程"));
    pageHint->setObjectName("pageHint");
    titleBox->addWidget(pageTitle);
    titleBox->addWidget(pageHint);

    m_runBadge = new QLabel(QStringLiteral("未启动"));
    m_runBadge->setObjectName("runBadge");

    m_startStopButton = new QPushButton(QStringLiteral("启动监听"));
    m_startStopButton->setObjectName("primaryButton");

    auto *scanButton = new QPushButton(QStringLiteral("立即扫描"));
    scanButton->setObjectName("ghostButton");
    connect(scanButton, &QPushButton::clicked, m_service, &DetectionService::manualScan);

    auto *pullRulesButton = new QPushButton(QStringLiteral("拉取规则"));
    pullRulesButton->setObjectName("ghostButton");
    connect(pullRulesButton, &QPushButton::clicked, m_service, &DetectionService::pullRulesFromServer);

    topBarLayout->addLayout(titleBox);
    topBarLayout->addStretch();
    topBarLayout->addWidget(m_runBadge);
    topBarLayout->addWidget(scanButton);
    topBarLayout->addWidget(pullRulesButton);
    topBarLayout->addWidget(m_startStopButton);

    m_stack = new QStackedWidget;
    m_stack->addWidget(buildOverviewPage());
    m_stack->addWidget(buildMonitoringPage());
    m_stack->addWidget(buildRulesPage());
    m_stack->addWidget(buildLogsPage());
    m_stack->addWidget(buildSystemPage());

    contentLayout->addWidget(topBar);
    contentLayout->addWidget(m_stack, 1);

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(content, 1);

    setCentralWidget(central);
    statusBar()->showMessage(QStringLiteral("Ready"));
}

QWidget *MainWindow::buildOverviewPage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setSpacing(16);

    auto *cardGrid = new QGridLayout;
    cardGrid->setHorizontalSpacing(14);
    cardGrid->setVerticalSpacing(14);
    cardGrid->addWidget(createStatCard(QStringLiteral("监控目录"), &m_dirsValue, QStringLiteral("当前已配置的监听目录数量")), 0, 0);
    cardGrid->addWidget(createStatCard(QStringLiteral("有效规则"), &m_rulesValue, QStringLiteral("已启用并可正常编译的规则数量")), 0, 1);
    cardGrid->addWidget(createStatCard(QStringLiteral("日志总量"), &m_eventValue, QStringLiteral("当前客户端本地累计命中日志数量")), 1, 0);
    cardGrid->addWidget(createStatCard(QStringLiteral("高危事件"), &m_highValue, QStringLiteral("严重级别为 High 的日志数量")), 1, 1);
    layout->addLayout(cardGrid);

    auto *recentCard = new QFrame;
    recentCard->setObjectName("card");
    auto *recentLayout = new QVBoxLayout(recentCard);
    auto *recentTitle = new QLabel(QStringLiteral("最近检测事件"));
    recentTitle->setObjectName("sectionTitle");
    recentLayout->addWidget(recentTitle);

    m_recentEventsTable = new QTableWidget;
    m_recentEventsTable->setAlternatingRowColors(true);
    m_recentEventsTable->setColumnCount(7);
    m_recentEventsTable->setHorizontalHeaderLabels({
        QStringLiteral("时间"),
        QStringLiteral("文件名"),
        QStringLiteral("规则"),
        QStringLiteral("级别"),
        QStringLiteral("类别"),
        QStringLiteral("命中内容"),
        QStringLiteral("上报")
    });
    m_recentEventsTable->verticalHeader()->setVisible(false);
    m_recentEventsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_recentEventsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_recentEventsTable->horizontalHeader()->setStretchLastSection(true);
    m_recentEventsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_recentEventsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_recentEventsTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_recentEventsTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    recentLayout->addWidget(m_recentEventsTable);

    layout->addWidget(recentCard, 1);
    return page;
}

QWidget *MainWindow::buildMonitoringPage()
{
    auto *page = new QWidget;
    auto *layout = new QHBoxLayout(page);
    layout->setSpacing(16);

    auto *dirCard = new QFrame;
    dirCard->setObjectName("card");
    auto *dirLayout = new QVBoxLayout(dirCard);

    auto *dirTitle = new QLabel(QStringLiteral("监控目录"));
    dirTitle->setObjectName("sectionTitle");
    auto *dirHint = new QLabel(QStringLiteral("支持递归监听目录，启动后将使用 QFileSystemWatcher 与定时快照组合检测文件变化。"));
    dirHint->setObjectName("mutedLabel");
    dirHint->setWordWrap(true);

    m_directoryList = new QListWidget;
    m_directoryList->setObjectName("directoryList");

    auto *dirButtonRow = new QHBoxLayout;
    auto *addDirButton = new QPushButton(QStringLiteral("添加目录"));
    addDirButton->setObjectName("primaryButton");
    auto *removeDirButton = new QPushButton(QStringLiteral("移除选中"));
    removeDirButton->setObjectName("ghostButton");
    dirButtonRow->addWidget(addDirButton);
    dirButtonRow->addWidget(removeDirButton);

    dirLayout->addWidget(dirTitle);
    dirLayout->addWidget(dirHint);
    dirLayout->addWidget(m_directoryList, 1);
    dirLayout->addLayout(dirButtonRow);

    connect(addDirButton, &QPushButton::clicked, this, &MainWindow::addMonitorDirectory);
    connect(removeDirButton, &QPushButton::clicked, this, &MainWindow::removeSelectedDirectory);

    auto *configCard = new QFrame;
    configCard->setObjectName("card");
    auto *configLayout = new QVBoxLayout(configCard);

    auto *configTitle = new QLabel(QStringLiteral("检测与联调配置"));
    configTitle->setObjectName("sectionTitle");
    auto *configHint = new QLabel(QStringLiteral("这里控制扫描间隔、支持后缀、读取大小上限、自动上报和管理端接口地址。"));
    configHint->setObjectName("mutedLabel");
    configHint->setWordWrap(true);

    auto *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignLeft);

    m_serverUrlEdit = new QLineEdit;
    m_serverUrlEdit->setPlaceholderText(QStringLiteral("例如：http://127.0.0.1:5000"));

    m_intervalSpin = new QSpinBox;
    m_intervalSpin->setRange(1, 60);
    m_intervalSpin->setSuffix(QStringLiteral(" 秒"));

    m_extensionsEdit = new QLineEdit;
    m_extensionsEdit->setPlaceholderText(QStringLiteral("txt, log, json, cpp, h, py ..."));

    m_maxBytesSpin = new QSpinBox;
    m_maxBytesSpin->setRange(64, 4096);
    m_maxBytesSpin->setSuffix(QStringLiteral(" KB"));

    m_autoSyncCheck = new QCheckBox(QStringLiteral("命中后自动上报到管理端"));

    form->addRow(QStringLiteral("管理端地址"), m_serverUrlEdit);
    form->addRow(QStringLiteral("扫描间隔"), m_intervalSpin);
    form->addRow(QStringLiteral("支持后缀"), m_extensionsEdit);
    form->addRow(QStringLiteral("读取上限"), m_maxBytesSpin);
    form->addRow(QString(), m_autoSyncCheck);

    auto *buttonRow = new QHBoxLayout;
    auto *applyButton = new QPushButton(QStringLiteral("应用配置"));
    applyButton->setObjectName("primaryButton");
    auto *heartbeatButton = new QPushButton(QStringLiteral("发送心跳"));
    heartbeatButton->setObjectName("ghostButton");
    buttonRow->addWidget(applyButton);
    buttonRow->addWidget(heartbeatButton);
    buttonRow->addStretch();

    connect(applyButton, &QPushButton::clicked, this, &MainWindow::applySettings);
    connect(heartbeatButton, &QPushButton::clicked, m_service, &DetectionService::sendHeartbeat);

    configLayout->addWidget(configTitle);
    configLayout->addWidget(configHint);
    configLayout->addLayout(form);
    configLayout->addStretch();
    configLayout->addLayout(buttonRow);

    layout->addWidget(dirCard, 1);
    layout->addWidget(configCard, 1);
    return page;
}

QWidget *MainWindow::buildRulesPage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setSpacing(16);

    auto *tableCard = new QFrame;
    tableCard->setObjectName("card");
    auto *tableLayout = new QVBoxLayout(tableCard);

    auto *title = new QLabel(QStringLiteral("规则列表"));
    title->setObjectName("sectionTitle");
    auto *hint = new QLabel(QStringLiteral("管理端可以下发规则；客户端也支持本地维护、增删改和保存。"));
    hint->setObjectName("mutedLabel");
    hint->setWordWrap(true);

    m_rulesTable = new QTableWidget;
    m_rulesTable->setAlternatingRowColors(true);
    m_rulesTable->setColumnCount(7);
    m_rulesTable->setHorizontalHeaderLabels({
        QStringLiteral("ID"),
        QStringLiteral("名称"),
        QStringLiteral("模式"),
        QStringLiteral("级别"),
        QStringLiteral("分类"),
        QStringLiteral("启用"),
        QStringLiteral("说明")
    });
    m_rulesTable->verticalHeader()->setVisible(false);
    m_rulesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_rulesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_rulesTable->horizontalHeader()->setStretchLastSection(true);
    m_rulesTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_rulesTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_rulesTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_rulesTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    m_rulesTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::ResizeToContents);

    tableLayout->addWidget(title);
    tableLayout->addWidget(hint);
    tableLayout->addWidget(m_rulesTable);

    auto *editorCard = new QFrame;
    editorCard->setObjectName("card");
    auto *editorLayout = new QVBoxLayout(editorCard);

    auto *editorTitle = new QLabel(QStringLiteral("规则编辑器"));
    editorTitle->setObjectName("sectionTitle");

    auto *form = new QFormLayout;
    m_ruleIdEdit = new QLineEdit;
    m_ruleNameEdit = new QLineEdit;
    m_ruleCategoryEdit = new QLineEdit;
    m_ruleSeverityCombo = new QComboBox;
    m_ruleSeverityCombo->addItems({QStringLiteral("High"), QStringLiteral("Medium"), QStringLiteral("Low")});
    m_ruleEnabledCheck = new QCheckBox(QStringLiteral("启用该规则"));
    m_rulePatternEdit = new QLineEdit;
    m_ruleDescEdit = new QPlainTextEdit;
    m_ruleDescEdit->setMaximumHeight(84);

    form->addRow(QStringLiteral("规则 ID"), m_ruleIdEdit);
    form->addRow(QStringLiteral("规则名称"), m_ruleNameEdit);
    form->addRow(QStringLiteral("分类"), m_ruleCategoryEdit);
    form->addRow(QStringLiteral("严重级别"), m_ruleSeverityCombo);
    form->addRow(QStringLiteral("正则模式"), m_rulePatternEdit);
    form->addRow(QStringLiteral("启用状态"), m_ruleEnabledCheck);
    form->addRow(QStringLiteral("说明"), m_ruleDescEdit);

    auto *buttonRow = new QHBoxLayout;
    auto *addButton = new QPushButton(QStringLiteral("新增规则"));
    addButton->setObjectName("primaryButton");
    auto *updateButton = new QPushButton(QStringLiteral("更新选中"));
    updateButton->setObjectName("ghostButton");
    auto *deleteButton = new QPushButton(QStringLiteral("删除选中"));
    deleteButton->setObjectName("dangerButton");
    auto *clearButton = new QPushButton(QStringLiteral("清空表单"));
    clearButton->setObjectName("ghostButton");
    auto *pullButton = new QPushButton(QStringLiteral("从服务端拉取"));
    pullButton->setObjectName("ghostButton");

    buttonRow->addWidget(addButton);
    buttonRow->addWidget(updateButton);
    buttonRow->addWidget(deleteButton);
    buttonRow->addWidget(clearButton);
    buttonRow->addWidget(pullButton);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::appendRuleFromEditor);
    connect(updateButton, &QPushButton::clicked, this, &MainWindow::updateSelectedRuleFromEditor);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteSelectedRule);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::clearRuleEditor);
    connect(pullButton, &QPushButton::clicked, m_service, &DetectionService::pullRulesFromServer);

    editorLayout->addWidget(editorTitle);
    editorLayout->addLayout(form);
    editorLayout->addLayout(buttonRow);

    layout->addWidget(tableCard, 2);
    layout->addWidget(editorCard, 1);
    return page;
}

QWidget *MainWindow::buildLogsPage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setSpacing(16);

    auto *filterCard = new QFrame;
    filterCard->setObjectName("card");
    auto *filterLayout = new QHBoxLayout(filterCard);

    m_logSearchEdit = new QLineEdit;
    m_logSearchEdit->setPlaceholderText(QStringLiteral("按文件名、规则名或命中内容搜索"));
    m_logSeverityCombo = new QComboBox;
    m_logSeverityCombo->addItems({QStringLiteral("全部"), QStringLiteral("High"), QStringLiteral("Medium"), QStringLiteral("Low")});

    auto *exportButton = new QPushButton(QStringLiteral("导出 CSV"));
    exportButton->setObjectName("primaryButton");

    filterLayout->addWidget(new QLabel(QStringLiteral("搜索")));
    filterLayout->addWidget(m_logSearchEdit, 1);
    filterLayout->addWidget(new QLabel(QStringLiteral("级别")));
    filterLayout->addWidget(m_logSeverityCombo);
    filterLayout->addStretch();
    filterLayout->addWidget(exportButton);

    connect(exportButton, &QPushButton::clicked, this, &MainWindow::exportLogs);
    connect(m_logSearchEdit, &QLineEdit::textChanged, this, &MainWindow::updateLogsTable);
    connect(m_logSeverityCombo, &QComboBox::currentTextChanged, this, &MainWindow::updateLogsTable);

    auto *tableCard = new QFrame;
    tableCard->setObjectName("card");
    auto *tableLayout = new QVBoxLayout(tableCard);

    auto *title = new QLabel(QStringLiteral("检测日志"));
    title->setObjectName("sectionTitle");

    m_logsTable = new QTableWidget;
    m_logsTable->setAlternatingRowColors(true);
    m_logsTable->setColumnCount(8);
    m_logsTable->setHorizontalHeaderLabels({
        QStringLiteral("时间"),
        QStringLiteral("文件名"),
        QStringLiteral("规则"),
        QStringLiteral("级别"),
        QStringLiteral("分类"),
        QStringLiteral("命中内容"),
        QStringLiteral("动作"),
        QStringLiteral("已上报")
    });
    m_logsTable->verticalHeader()->setVisible(false);
    m_logsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_logsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_logsTable->horizontalHeader()->setStretchLastSection(true);
    m_logsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_logsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_logsTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_logsTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_logsTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);

    m_logDetailBrowser = new QTextBrowser;
    m_logDetailBrowser->setMinimumHeight(180);

    tableLayout->addWidget(title);
    tableLayout->addWidget(m_logsTable, 1);
    tableLayout->addWidget(m_logDetailBrowser);

    layout->addWidget(filterCard);
    layout->addWidget(tableCard, 1);
    return page;
}

QWidget *MainWindow::buildSystemPage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setSpacing(16);

    auto *infoCard = new QFrame;
    infoCard->setObjectName("card");
    auto *infoLayout = new QVBoxLayout(infoCard);

    auto *title = new QLabel(QStringLiteral("系统信息与联调状态"));
    title->setObjectName("sectionTitle");
    auto *hint = new QLabel(QStringLiteral("这里用于查看客户端标识、规则文件路径、日志文件路径、运行状态和最近一次提示信息。"));
    hint->setObjectName("mutedLabel");
    hint->setWordWrap(true);

    m_systemInfoBrowser = new QTextBrowser;
    m_systemInfoBrowser->setMinimumHeight(320);

    auto *buttonRow = new QHBoxLayout;
    auto *workspaceButton = new QPushButton(QStringLiteral("打开工作目录"));
    workspaceButton->setObjectName("primaryButton");
    auto *heartbeatButton = new QPushButton(QStringLiteral("发送心跳"));
    heartbeatButton->setObjectName("ghostButton");
    auto *reloadRulesButton = new QPushButton(QStringLiteral("重载本地规则"));
    reloadRulesButton->setObjectName("ghostButton");

    buttonRow->addWidget(workspaceButton);
    buttonRow->addWidget(heartbeatButton);
    buttonRow->addWidget(reloadRulesButton);
    buttonRow->addStretch();

    connect(workspaceButton, &QPushButton::clicked, this, &MainWindow::openWorkspace);
    connect(heartbeatButton, &QPushButton::clicked, m_service, &DetectionService::sendHeartbeat);
    connect(reloadRulesButton, &QPushButton::clicked, m_service, [this]() {
        QString error;
        if (!m_service->loadRules(&error)) {
            QMessageBox::warning(this, QStringLiteral("重载失败"), error);
        }
    });

    infoLayout->addWidget(title);
    infoLayout->addWidget(hint);
    infoLayout->addWidget(m_systemInfoBrowser);
    infoLayout->addLayout(buttonRow);

    layout->addWidget(infoCard);
    layout->addStretch();
    return page;
}

QFrame *MainWindow::createStatCard(const QString &title, QLabel **valueLabel, const QString &hint)
{
    auto *card = new QFrame;
    card->setObjectName("card");
    auto *layout = new QVBoxLayout(card);
    layout->setSpacing(4);

    auto *titleLabel = new QLabel(title);
    titleLabel->setObjectName("cardTitle");

    auto *value = new QLabel(QStringLiteral("0"));
    value->setObjectName("cardValue");

    auto *hintLabel = new QLabel(hint);
    hintLabel->setObjectName("cardHint");
    hintLabel->setWordWrap(true);

    layout->addWidget(titleLabel);
    layout->addWidget(value);
    layout->addWidget(hintLabel);
    layout->addStretch();

    *valueLabel = value;
    return card;
}

void MainWindow::setupConnections()
{
    connect(m_navList, &QListWidget::currentRowChanged, m_stack, &QStackedWidget::setCurrentIndex);
    connect(m_startStopButton, &QPushButton::clicked, this, &MainWindow::toggleService);

    connect(m_service, &DetectionService::overviewUpdated, this, &MainWindow::updateOverview);
    connect(m_service, &DetectionService::rulesUpdated, this, &MainWindow::updateRulesTable);
    connect(m_service, &DetectionService::eventsUpdated, this, &MainWindow::updateLogsTable);
    connect(m_service, &DetectionService::stateChanged, this, &MainWindow::updateTopStatus);
    connect(m_service, &DetectionService::message, this, [this](const QString &text) {
        m_lastStatusMessage = text;
        showMessage(text);
        updateSystemInfo();
    });

    connect(m_rulesTable, &QTableWidget::cellClicked, this, &MainWindow::loadRuleIntoEditor);
    connect(m_logsTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::showSelectedLogDetails);
}

void MainWindow::loadSettings()
{
    const QString savedClientId = m_settings->value("system/client_id", m_service->clientId()).toString();
    m_service->setClientId(savedClientId);

    const QStringList directories = m_settings->value("monitor/directories").toStringList();
    for (const QString &dir : directories) {
        if (!dir.isEmpty()) {
            m_directoryList->addItem(dir);
        }
    }

    m_serverUrlEdit->setText(m_settings->value("server/url", "http://127.0.0.1:5000").toString());
    m_intervalSpin->setValue(m_settings->value("monitor/interval_seconds", 3).toInt());

    const QStringList defaultExts = m_service->supportedExtensions();
    const QStringList exts = m_settings->value("monitor/extensions", defaultExts).toStringList();
    m_extensionsEdit->setText(exts.join(", "));

    m_maxBytesSpin->setValue(m_settings->value("monitor/max_kb", 256).toInt());
    m_autoSyncCheck->setChecked(m_settings->value("server/auto_sync", true).toBool());
}

void MainWindow::applySettingsToService(bool persist)
{
    QStringList directories;
    for (int i = 0; i < m_directoryList->count(); ++i) {
        directories.append(m_directoryList->item(i)->text());
    }

    const QStringList extensions = m_extensionsEdit->text().split(',', Qt::SkipEmptyParts);
    QStringList normalizedExtensions;
    for (const QString &ext : extensions) {
        normalizedExtensions.append(ext.trimmed());
    }

    m_service->setMonitoredDirectories(directories);
    m_service->setServerUrl(m_serverUrlEdit->text().trimmed());
    m_service->setScanInterval(m_intervalSpin->value() * 1000);
    m_service->setSupportedExtensions(normalizedExtensions);
    m_service->setMaxReadBytes(m_maxBytesSpin->value() * 1024);
    m_service->setAutoSync(m_autoSyncCheck->isChecked());

    if (persist) {
        m_settings->setValue("system/client_id", m_service->clientId());
        m_settings->setValue("monitor/directories", directories);
        m_settings->setValue("server/url", m_serverUrlEdit->text().trimmed());
        m_settings->setValue("monitor/interval_seconds", m_intervalSpin->value());
        m_settings->setValue("monitor/extensions", normalizedExtensions);
        m_settings->setValue("monitor/max_kb", m_maxBytesSpin->value());
        m_settings->setValue("server/auto_sync", m_autoSyncCheck->isChecked());
        m_settings->sync();
    }

    updateOverview();
    updateSystemInfo();
}

void MainWindow::showMessage(const QString &message, int timeout)
{
    statusBar()->showMessage(message, timeout);
}

QString MainWindow::workspaceDir() const
{
    const QString dir = QDir::cleanPath(QCoreApplication::applicationDirPath() + "/workspace");
    QDir().mkpath(dir);
    return dir;
}

RuleItem MainWindow::editorRule() const
{
    RuleItem rule;
    rule.id = m_ruleIdEdit->text().trimmed();
    if (rule.id.isEmpty()) {
        rule.id = safeRuleId(m_ruleNameEdit->text());
    }
    rule.name = m_ruleNameEdit->text().trimmed();
    rule.category = m_ruleCategoryEdit->text().trimmed();
    rule.severity = m_ruleSeverityCombo->currentText();
    rule.pattern = m_rulePatternEdit->text().trimmed();
    rule.description = m_ruleDescEdit->toPlainText().trimmed();
    rule.enabled = m_ruleEnabledCheck->isChecked();
    rule.valid = true;
    return rule;
}

void MainWindow::updateSystemInfo()
{
    if (!m_systemInfoBrowser) {
        return;
    }

    const QString html = QStringLiteral(
                             "<h3>客户端状态</h3>"
                             "<p><b>Client ID:</b> %1</p>"
                             "<p><b>Host:</b> %2</p>"
                             "<p><b>运行状态:</b> %3</p>"
                             "<p><b>管理端地址:</b> %4</p>"
                             "<p><b>规则文件:</b> %5</p>"
                             "<p><b>日志文件:</b> %6</p>"
                             "<p><b>工作目录:</b> %7</p>"
                             "<p><b>自动上报:</b> %8</p>"
                             "<p><b>最近提示:</b> %9</p>")
                             .arg(htmlEscape(m_service->clientId()))
                             .arg(htmlEscape(m_service->hostName()))
                             .arg(m_service->isRunning() ? QStringLiteral("运行中") : QStringLiteral("已停止"))
                             .arg(htmlEscape(m_service->serverUrl()))
                             .arg(htmlEscape(m_service->rulesPath()))
                             .arg(htmlEscape(m_service->logsPath()))
                             .arg(htmlEscape(m_service->workspaceDir()))
                             .arg(m_service->autoSync() ? QStringLiteral("开启") : QStringLiteral("关闭"))
                             .arg(htmlEscape(m_lastStatusMessage.isEmpty() ? QStringLiteral("暂无") : m_lastStatusMessage));

    m_systemInfoBrowser->setHtml(html);
}

void MainWindow::toggleService()
{
    applySettingsToService(true);
    if (m_service->isRunning()) {
        m_service->stop();
    } else {
        m_service->start();
    }
}

void MainWindow::addMonitorDirectory()
{
    const QString dir = QFileDialog::getExistingDirectory(this, QStringLiteral("选择监控目录"));
    if (dir.isEmpty()) {
        return;
    }

    for (int i = 0; i < m_directoryList->count(); ++i) {
        if (m_directoryList->item(i)->text() == dir) {
            return;
        }
    }
    m_directoryList->addItem(dir);
}

void MainWindow::removeSelectedDirectory()
{
    delete m_directoryList->takeItem(m_directoryList->currentRow());
}

void MainWindow::applySettings()
{
    applySettingsToService(true);
    showMessage(QStringLiteral("配置已应用"));
}

void MainWindow::updateOverview()
{
    m_dirsValue->setText(QString::number(m_service->monitoredDirectories().size()));
    m_rulesValue->setText(QString::number(m_service->activeRuleCount()));
    m_eventValue->setText(QString::number(m_service->eventCount()));
    m_highValue->setText(QString::number(m_service->highSeverityCount()));

    const QVector<DetectionEvent> events = m_service->events();
    const int rowCount = qMin(10, events.size());
    m_recentEventsTable->setRowCount(rowCount);

    for (int row = 0; row < rowCount; ++row) {
        const DetectionEvent &event = events.at(row);
        m_recentEventsTable->setItem(row, 0, readOnlyItem(event.time));
        m_recentEventsTable->setItem(row, 1, readOnlyItem(event.fileName));
        m_recentEventsTable->setItem(row, 2, readOnlyItem(event.ruleName));

        auto *severityItem = readOnlyItem(event.severity);
        decorateSeverity(severityItem, event.severity);
        m_recentEventsTable->setItem(row, 3, severityItem);

        m_recentEventsTable->setItem(row, 4, readOnlyItem(event.category));
        m_recentEventsTable->setItem(row, 5, readOnlyItem(event.matchedText));
        m_recentEventsTable->setItem(row, 6, readOnlyItem(event.reported ? QStringLiteral("Yes") : QStringLiteral("No")));
    }

    updateTopStatus();
    updateSystemInfo();
}

void MainWindow::updateRulesTable()
{
    const QVector<RuleItem> rules = m_service->rules();
    m_rulesTable->setRowCount(rules.size());

    for (int row = 0; row < rules.size(); ++row) {
        const RuleItem &rule = rules.at(row);
        m_rulesTable->setItem(row, 0, readOnlyItem(rule.id));
        m_rulesTable->setItem(row, 1, readOnlyItem(rule.name));
        m_rulesTable->setItem(row, 2, readOnlyItem(rule.pattern));

        auto *severityItem = readOnlyItem(rule.severity);
        decorateSeverity(severityItem, rule.severity);
        m_rulesTable->setItem(row, 3, severityItem);

        m_rulesTable->setItem(row, 4, readOnlyItem(rule.category));
        m_rulesTable->setItem(row, 5, readOnlyItem(rule.enabled ? QStringLiteral("是") : QStringLiteral("否")));
        m_rulesTable->setItem(row, 6, readOnlyItem(rule.description));
    }

    updateOverview();
}

void MainWindow::updateLogsTable()
{
    const QString keyword = m_logSearchEdit->text().trimmed();
    const QString severityFilter = m_logSeverityCombo->currentText();

    QVector<DetectionEvent> filtered;
    for (const DetectionEvent &event : m_service->events()) {
        const bool severityMatch = (severityFilter == QStringLiteral("全部")) || (event.severity.compare(severityFilter, Qt::CaseInsensitive) == 0);
        const bool keywordMatch = keyword.isEmpty()
                                  || event.fileName.contains(keyword, Qt::CaseInsensitive)
                                  || event.ruleName.contains(keyword, Qt::CaseInsensitive)
                                  || event.matchedText.contains(keyword, Qt::CaseInsensitive);
        if (severityMatch && keywordMatch) {
            filtered.append(event);
        }
    }

    m_logsTable->setRowCount(filtered.size());
    for (int row = 0; row < filtered.size(); ++row) {
        const DetectionEvent &event = filtered.at(row);

        auto *timeItem = readOnlyItem(event.time);
        timeItem->setData(Qt::UserRole, event.id);
        m_logsTable->setItem(row, 0, timeItem);
        m_logsTable->setItem(row, 1, readOnlyItem(event.fileName));
        m_logsTable->setItem(row, 2, readOnlyItem(event.ruleName));

        auto *severityItem = readOnlyItem(event.severity);
        decorateSeverity(severityItem, event.severity);
        m_logsTable->setItem(row, 3, severityItem);

        m_logsTable->setItem(row, 4, readOnlyItem(event.category));
        m_logsTable->setItem(row, 5, readOnlyItem(event.matchedText));
        m_logsTable->setItem(row, 6, readOnlyItem(event.action));
        m_logsTable->setItem(row, 7, readOnlyItem(event.reported ? QStringLiteral("Yes") : QStringLiteral("No")));
    }

    if (filtered.isEmpty()) {
        m_logDetailBrowser->setHtml(QStringLiteral("<p>暂无符合筛选条件的日志。</p>"));
    } else if (m_logsTable->currentRow() < 0) {
        m_logsTable->selectRow(0);
        showSelectedLogDetails();
    }

    updateOverview();
}

void MainWindow::updateTopStatus()
{
    if (m_service->isRunning()) {
        m_runBadge->setText(QStringLiteral("运行中"));
        m_runBadge->setStyleSheet(QStringLiteral("background:#dcfce7;color:#166534;border-radius:999px;padding:6px 14px;font-weight:600;"));
        m_startStopButton->setText(QStringLiteral("停止监听"));
    } else {
        m_runBadge->setText(QStringLiteral("未启动"));
        m_runBadge->setStyleSheet(QStringLiteral("background:#e2e8f0;color:#334155;border-radius:999px;padding:6px 14px;font-weight:600;"));
        m_startStopButton->setText(QStringLiteral("启动监听"));
    }
}

void MainWindow::loadRuleIntoEditor(int row, int)
{
    if (row < 0 || row >= m_rulesTable->rowCount()) {
        return;
    }

    auto textAt = [this, row](int col) -> QString {
        const QTableWidgetItem *item = m_rulesTable->item(row, col);
        return item ? item->text() : QString();
    };

    m_ruleIdEdit->setText(textAt(0));
    m_ruleNameEdit->setText(textAt(1));
    m_rulePatternEdit->setText(textAt(2));
    m_ruleSeverityCombo->setCurrentText(textAt(3));
    m_ruleCategoryEdit->setText(textAt(4));
    m_ruleEnabledCheck->setChecked(textAt(5) == QStringLiteral("是"));
    m_ruleDescEdit->setPlainText(textAt(6));
}

void MainWindow::appendRuleFromEditor()
{
    const RuleItem rule = editorRule();
    if (rule.name.isEmpty() || rule.pattern.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("信息不完整"), QStringLiteral("规则名称和正则模式不能为空。"));
        return;
    }

    QVector<RuleItem> rules = m_service->rules();
    for (const RuleItem &item : rules) {
        if (item.id == rule.id) {
            QMessageBox::warning(this, QStringLiteral("规则重复"), QStringLiteral("当前规则 ID 已存在，请修改后再新增。"));
            return;
        }
    }

    rules.append(rule);
    m_service->setRules(rules);
    clearRuleEditor();
    showMessage(QStringLiteral("规则已新增"));
}

void MainWindow::updateSelectedRuleFromEditor()
{
    const int row = m_rulesTable->currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("请选择规则"), QStringLiteral("请先在表格中选择要更新的规则。"));
        return;
    }

    const RuleItem rule = editorRule();
    if (rule.name.isEmpty() || rule.pattern.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("信息不完整"), QStringLiteral("规则名称和正则模式不能为空。"));
        return;
    }

    QVector<RuleItem> rules = m_service->rules();
    if (row >= 0 && row < rules.size()) {
        rules[row] = rule;
        m_service->setRules(rules);
        showMessage(QStringLiteral("规则已更新"));
    }
}

void MainWindow::deleteSelectedRule()
{
    const int row = m_rulesTable->currentRow();
    if (row < 0) {
        return;
    }

    QVector<RuleItem> rules = m_service->rules();
    if (row >= 0 && row < rules.size()) {
        rules.removeAt(row);
        m_service->setRules(rules);
        clearRuleEditor();
        showMessage(QStringLiteral("规则已删除"));
    }
}

void MainWindow::clearRuleEditor()
{
    m_ruleIdEdit->clear();
    m_ruleNameEdit->clear();
    m_ruleCategoryEdit->clear();
    m_ruleSeverityCombo->setCurrentText(QStringLiteral("Medium"));
    m_ruleEnabledCheck->setChecked(true);
    m_rulePatternEdit->clear();
    m_ruleDescEdit->clear();
}

void MainWindow::exportLogs()
{
    const QString defaultPath = workspaceDir() + "/data/detection_logs.csv";
    const QString filePath = QFileDialog::getSaveFileName(this, QStringLiteral("导出日志"), defaultPath, QStringLiteral("CSV Files (*.csv)"));
    if (filePath.isEmpty()) {
        return;
    }

    QString error;
    if (!m_service->exportLogsCsv(filePath, &error)) {
        QMessageBox::warning(this, QStringLiteral("导出失败"), error);
        return;
    }

    showMessage(QStringLiteral("日志已导出"));
}

void MainWindow::showSelectedLogDetails()
{
    const int row = m_logsTable->currentRow();
    if (row < 0) {
        return;
    }

    const QTableWidgetItem *timeItem = m_logsTable->item(row, 0);
    if (!timeItem) {
        return;
    }

    const QString eventId = timeItem->data(Qt::UserRole).toString();
    for (const DetectionEvent &event : m_service->events()) {
        if (event.id != eventId) {
            continue;
        }

        const QString html = QStringLiteral(
                                 "<h3>日志详情</h3>"
                                 "<p><b>时间:</b> %1</p>"
                                 "<p><b>文件名:</b> %2</p>"
                                 "<p><b>文件路径:</b> %3</p>"
                                 "<p><b>规则:</b> %4</p>"
                                 "<p><b>级别:</b> %5</p>"
                                 "<p><b>分类:</b> %6</p>"
                                 "<p><b>命中内容:</b> %7</p>"
                                 "<p><b>上下文摘录:</b> %8</p>"
                                 "<p><b>动作:</b> %9</p>"
                                 "<p><b>客户端:</b> %10 / %11</p>"
                                 "<p><b>上报状态:</b> %12</p>")
                                 .arg(htmlEscape(event.time))
                                 .arg(htmlEscape(event.fileName))
                                 .arg(htmlEscape(event.filePath))
                                 .arg(htmlEscape(event.ruleName))
                                 .arg(htmlEscape(event.severity))
                                 .arg(htmlEscape(event.category))
                                 .arg(htmlEscape(event.matchedText))
                                 .arg(htmlEscape(event.excerpt))
                                 .arg(htmlEscape(event.action))
                                 .arg(htmlEscape(event.clientId))
                                 .arg(htmlEscape(event.hostName))
                                 .arg(event.reported ? QStringLiteral("Yes") : QStringLiteral("No"));
        m_logDetailBrowser->setHtml(html);
        break;
    }
}

void MainWindow::openWorkspace()
{
    QDesktopServices::openUrl(QUrl::fromLocalFile(workspaceDir()));
}
