#ifndef FILEMONITOR_H
#define FILEMONITOR_H

#include <QDateTime>
#include <QFileInfo>
#include <QFileSystemWatcher>
#include <QHash>
#include <QObject>
#include <QStringList>
#include <QTimer>

class FileMonitor : public QObject
{
    Q_OBJECT

public:
    explicit FileMonitor(QObject *parent = nullptr);

    void setDirectories(const QStringList &directories);
    QStringList directories() const;

    void setScanInterval(int milliseconds);
    int scanInterval() const;

    bool isRunning() const;
    QStringList discoverFiles() const;

public slots:
    void start();
    void stop();
    void manualScan(bool emitExisting = true);

signals:
    void fileDetected(const QString &filePath);
    void monitorMessage(const QString &message);

private slots:
    void scheduleImmediateScan();
    void scanSnapshot();

private:
    void rebuildWatchList();
    QStringList recursiveDirectories() const;
    void scanSnapshotInternal(bool emitAllCurrentFiles);
    bool shouldTrackFile(const QFileInfo &info) const;

    QStringList m_directories;
    QFileSystemWatcher m_watcher;
    QTimer m_scanTimer;
    QTimer m_debounceTimer;
    bool m_running = false;
    bool m_hasBaseline = false;
    bool m_emitAllRequested = false;
    QHash<QString, QDateTime> m_lastModified;
    QHash<QString, qint64> m_lastSizes;
};

#endif // FILEMONITOR_H
