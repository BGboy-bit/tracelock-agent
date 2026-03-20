#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "detectionservice.h"

#include <QCheckBox>
#include <QCloseEvent>
#include <QComboBox>
#include <QFrame>
#include <QLineEdit>
#include <QLabel>
#include <QListWidget>
#include <QMainWindow>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSettings>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTableWidget>
#include <QTextBrowser>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void toggleService();
    void addMonitorDirectory();
    void removeSelectedDirectory();
    void applySettings();
    void updateOverview();
    void updateRulesTable();
    void updateLogsTable();
    void updateTopStatus();
    void loadRuleIntoEditor(int row, int column = 0);
    void appendRuleFromEditor();
    void updateSelectedRuleFromEditor();
    void deleteSelectedRule();
    void clearRuleEditor();
    void exportLogs();
    void showSelectedLogDetails();
    void openWorkspace();

private:
    void buildUi();
    QWidget *buildOverviewPage();
    QWidget *buildMonitoringPage();
    QWidget *buildRulesPage();
    QWidget *buildLogsPage();
    QWidget *buildSystemPage();
    QFrame *createStatCard(const QString &title, QLabel **valueLabel, const QString &hint);
    void setupConnections();
    void loadSettings();
    void applySettingsToService(bool persist);
    void showMessage(const QString &message, int timeout = 4000);
    QString workspaceDir() const;
    RuleItem editorRule() const;
    void updateSystemInfo();

    DetectionService *m_service = nullptr;
    QSettings *m_settings = nullptr;

    QListWidget *m_navList = nullptr;
    QStackedWidget *m_stack = nullptr;
    QPushButton *m_startStopButton = nullptr;
    QLabel *m_runBadge = nullptr;

    QLabel *m_dirsValue = nullptr;
    QLabel *m_rulesValue = nullptr;
    QLabel *m_eventValue = nullptr;
    QLabel *m_highValue = nullptr;

    QTableWidget *m_recentEventsTable = nullptr;

    QListWidget *m_directoryList = nullptr;
    QLineEdit *m_serverUrlEdit = nullptr;
    QSpinBox *m_intervalSpin = nullptr;
    QLineEdit *m_extensionsEdit = nullptr;
    QSpinBox *m_maxBytesSpin = nullptr;
    QCheckBox *m_autoSyncCheck = nullptr;

    QTableWidget *m_rulesTable = nullptr;
    QLineEdit *m_ruleIdEdit = nullptr;
    QLineEdit *m_ruleNameEdit = nullptr;
    QLineEdit *m_ruleCategoryEdit = nullptr;
    QComboBox *m_ruleSeverityCombo = nullptr;
    QCheckBox *m_ruleEnabledCheck = nullptr;
    QLineEdit *m_rulePatternEdit = nullptr;
    QPlainTextEdit *m_ruleDescEdit = nullptr;

    QTableWidget *m_logsTable = nullptr;
    QLineEdit *m_logSearchEdit = nullptr;
    QComboBox *m_logSeverityCombo = nullptr;
    QTextBrowser *m_logDetailBrowser = nullptr;

    QTextBrowser *m_systemInfoBrowser = nullptr;
    QString m_lastStatusMessage;
};

#endif // MAINWINDOW_H
