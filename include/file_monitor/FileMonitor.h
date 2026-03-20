/*******************************************************************************
 * 
 *
 * @file FileMonitor.h
 * @brief 定义目录监控器。
 *
 * @version 0.0.1
 * @author junzhe.zhu
 * @email
 * @date 2026-03-20
 *
 *******************************************************************************/

#ifndef QT_CLIENT_FILE_MONITOR_FILE_MONITOR_H
#define QT_CLIENT_FILE_MONITOR_FILE_MONITOR_H

#include <QDateTime>
#include <QHash>
#include <QObject>
#include <QString>
#include <QStringList>

#include "common/Types.h"

class QFileSystemWatcher;
class QTimer;

namespace dlp_client
{
/**
 * @class CFileMonitor
 * @brief 通过文件系统监听与定时扫描共同完成目录监控。
 */
class CFileMonitor : public QObject
{
    Q_OBJECT

public:
    explicit CFileMonitor(QObject* parent = nullptr);
    ~CFileMonitor() override = default;

    /**
     * @brief 设置扫描间隔。
     *
     * @param[in] scanIntervalMs 扫描间隔，单位毫秒。
     */
    void SetScanIntervalMs(int scanIntervalMs);

    /**
     * @brief 返回扫描间隔。
     *
     * @return 扫描间隔，单位毫秒。
     */
    int ScanIntervalMs() const;

    /**
     * @brief 增加监控目录。
     *
     * @param[in] directoryPath 目录路径。
     */
    void AddDirectory(const QString& directoryPath);

    /**
     * @brief 移除监控目录。
     *
     * @param[in] directoryPath 目录路径。
     */
    void RemoveDirectory(const QString& directoryPath);

    /**
     * @brief 返回当前监控目录列表。
     *
     * @return 目录列表。
     */
    QStringList MonitoredDirectories() const;

    /**
     * @brief 启动监控。
     */
    void Start();

    /**
     * @brief 停止监控。
     */
    void Stop();

    /**
     * @brief 立即执行一次扫描。
     */
    void ScanNow();

signals:
    void fileDetected(const QString& filePath, dlp_client::FileChangeType fileChangeType);

private:
    /**
     * @brief 文件快照。
     */
    struct SFileSnapshot
    {
        QDateTime lastModified; ///< 最后修改时间。
        qint64 fileSize{0};     ///< 文件大小。
    };

    void RefreshWatchers();
    QHash<QString, SFileSnapshot> CaptureSnapshot() const;
    QStringList CollectDirectories(const QString& rootPath) const;

    QStringList m_monitoredDirectories;            ///< 根监控目录。
    QFileSystemWatcher* m_fileSystemWatcher;      ///< Qt 文件监听器。
    QTimer* m_scanTimer;                          ///< 定时扫描器。
    QHash<QString, SFileSnapshot> m_fileSnapshots;///< 文件快照表。
    int m_scanIntervalMs{3000};                   ///< 扫描间隔。
};
} // namespace dlp_client

#endif // QT_CLIENT_FILE_MONITOR_FILE_MONITOR_H
