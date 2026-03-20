#include "filemonitor.h"

#include <QDir>
#include <QDirIterator>

FileMonitor::FileMonitor(QObject *parent)
    : QObject(parent)
{
    m_scanTimer.setInterval(2500);
    connect(&m_scanTimer, &QTimer::timeout, this, &FileMonitor::scanSnapshot);

    m_debounceTimer.setSingleShot(true);
    m_debounceTimer.setInterval(300);
    connect(&m_debounceTimer, &QTimer::timeout, this, &FileMonitor::scanSnapshot);

    connect(&m_watcher, &QFileSystemWatcher::directoryChanged, this, &FileMonitor::scheduleImmediateScan);
    connect(&m_watcher, &QFileSystemWatcher::fileChanged, this, &FileMonitor::scheduleImmediateScan);
}

void FileMonitor::setDirectories(const QStringList &directories)
{
    QStringList normalized;
    for (const QString &item : directories) {
        const QFileInfo info(item);
        if (info.exists() && info.isDir()) {
            const QString path = info.absoluteFilePath();
            if (!normalized.contains(path)) {
                normalized.append(path);
            }
        }
    }
    m_directories = normalized;
    rebuildWatchList();
}

QStringList FileMonitor::directories() const
{
    return m_directories;
}

void FileMonitor::setScanInterval(int milliseconds)
{
    if (milliseconds >= 500) {
        m_scanTimer.setInterval(milliseconds);
    }
}

int FileMonitor::scanInterval() const
{
    return m_scanTimer.interval();
}

bool FileMonitor::isRunning() const
{
    return m_running;
}

QStringList FileMonitor::discoverFiles() const
{
    QStringList files;
    for (const QString &root : m_directories) {
        QDirIterator it(root, QDir::Files | QDir::Readable | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);
        while (it.hasNext()) {
            const QString filePath = it.next();
            const QFileInfo info(filePath);
            if (shouldTrackFile(info)) {
                files.append(info.absoluteFilePath());
            }
        }
    }
    return files;
}

void FileMonitor::start()
{
    if (m_directories.isEmpty()) {
        emit monitorMessage(QStringLiteral("No directories configured for monitoring"));
        return;
    }

    m_running = true;
    rebuildWatchList();
    scanSnapshotInternal(false);
    m_scanTimer.start();
    emit monitorMessage(QStringLiteral("File monitoring started"));
}

void FileMonitor::stop()
{
    m_running = false;
    m_scanTimer.stop();
    m_debounceTimer.stop();
    emit monitorMessage(QStringLiteral("File monitoring stopped"));
}

void FileMonitor::manualScan(bool emitExisting)
{
    m_emitAllRequested = emitExisting;
    scanSnapshot();
}

void FileMonitor::scheduleImmediateScan()
{
    if (m_running) {
        m_debounceTimer.start();
    }
}

void FileMonitor::scanSnapshot()
{
    scanSnapshotInternal(m_emitAllRequested);
    m_emitAllRequested = false;
}

void FileMonitor::rebuildWatchList()
{
    if (!m_watcher.directories().isEmpty()) {
        m_watcher.removePaths(m_watcher.directories());
    }

    const QStringList allDirs = recursiveDirectories();
    if (!allDirs.isEmpty()) {
        m_watcher.addPaths(allDirs);
    }
}

QStringList FileMonitor::recursiveDirectories() const
{
    QStringList dirs;
    for (const QString &root : m_directories) {
        QFileInfo info(root);
        if (!info.exists() || !info.isDir()) {
            continue;
        }

        const QString rootPath = info.absoluteFilePath();
        if (!dirs.contains(rootPath)) {
            dirs.append(rootPath);
        }

        QDirIterator it(rootPath, QDir::Dirs | QDir::NoDotAndDotDot | QDir::Readable, QDirIterator::Subdirectories);
        while (it.hasNext()) {
            const QString path = it.next();
            if (!dirs.contains(path)) {
                dirs.append(path);
            }
        }
    }
    return dirs;
}

void FileMonitor::scanSnapshotInternal(bool emitAllCurrentFiles)
{
    rebuildWatchList();

    QHash<QString, QDateTime> currentModified;
    QHash<QString, qint64> currentSizes;

    for (const QString &filePath : discoverFiles()) {
        const QFileInfo info(filePath);
        if (!info.exists() || !info.isFile()) {
            continue;
        }

        const QString absolutePath = info.absoluteFilePath();
        const QDateTime lastModified = info.lastModified().toUTC();
        const qint64 size = info.size();

        currentModified.insert(absolutePath, lastModified);
        currentSizes.insert(absolutePath, size);

        const bool known = m_lastModified.contains(absolutePath);
        const bool changed = known
                             && (m_lastModified.value(absolutePath) != lastModified
                                 || m_lastSizes.value(absolutePath) != size);

        if (emitAllCurrentFiles) {
            emit fileDetected(absolutePath);
        } else if (m_hasBaseline && (!known || changed)) {
            emit fileDetected(absolutePath);
        }
    }

    m_lastModified = currentModified;
    m_lastSizes = currentSizes;
    m_hasBaseline = true;
}

bool FileMonitor::shouldTrackFile(const QFileInfo &info) const
{
    return info.exists() && info.isFile() && info.isReadable();
}
