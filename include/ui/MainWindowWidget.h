/*******************************************************************************
 * 
 *
 * @file MainWindowWidget.h
 * @brief 定义客户端主界面。
 *
 * @version 0.0.1
 * @author junzhe.zhu
 * @email
 * @date 2026-03-20
 *
 *******************************************************************************/

#ifndef QT_CLIENT_UI_MAIN_WINDOW_WIDGET_H
#define QT_CLIENT_UI_MAIN_WINDOW_WIDGET_H

#include <QMainWindow>
#include <memory>

#include "common/Types.h"

class QListWidget;
class QLineEdit;
class QPlainTextEdit;
class QTableWidget;

namespace dlp_client
{
class CApiClient;
class CDetectionService;
class CFileMonitor;
class CLogManager;

/**
 * @class CMainWindowWidget
 * @brief 敏感文件监控客户端主窗口。
 */
class CMainWindowWidget : public QMainWindow
{
    Q_OBJECT

public:
    explicit CMainWindowWidget(QWidget* parent = nullptr);
    ~CMainWindowWidget() override;

private slots:
    void onAddDirectoryClicked();
    void onRemoveDirectoryClicked();
    void onStartMonitorClicked();
    void onStopMonitorClicked();
    void onFetchRulesClicked();
    void onUploadLogsClicked();
    void onFileDetected(const QString& filePath, dlp_client::FileChangeType fileChangeType);
    void onRulesFetched(const QVector<SRuleDefinition>& ruleDefinitions);
    void onRequestFailed(const QString& errorMessage);

private:
    void InitUI();
    void InitConnections();
    void LoadStyleSheet();
    void RefreshDirectoryList();
    void RefreshRuleTable(const QVector<SRuleDefinition>& ruleDefinitions);
    void RefreshLogView();
    void AppendStatusMessage(const QString& message);

    CFileMonitor* m_fileMonitor;                         ///< 目录监控器。
    std::unique_ptr<CDetectionService> m_detectionService; ///< 检测服务。
    CApiClient* m_apiClient;                            ///< 网络客户端。
    std::unique_ptr<CLogManager> m_logManager;          ///< 日志管理器。

    QListWidget* m_directoryListWidget;                 ///< 目录列表。
    QTableWidget* m_ruleTableWidget;                    ///< 规则表格。
    QPlainTextEdit* m_logViewEdit;                      ///< 日志展示区。
    QLineEdit* m_serverBaseUrlLineEdit;                 ///< 服务端地址输入框。
};
} // namespace dlp_client

#endif // QT_CLIENT_UI_MAIN_WINDOW_WIDGET_H
