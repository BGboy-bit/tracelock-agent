// 

#include "file_monitor/FileMonitor.h"

#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QFileSystemWatcher>
#include <QTimer>

namespace dlp_client
{
CFileMonitor::CFileMonitor(QObject* parent)
    : QObject(parent),
      m_fileSystemWatcher(new QFileSystemWatcher(this)),
      m_scanTimer(new QTimer(this))
{
    m_scanTimer->setInterval(m_scanIntervalMs);

    connect(m_scanTimer, &QTimer::timeout, this, &CFileMonitor::ScanNow);
    connect(m_fileSystemWatcher, &QFileSystemWatcher::directoryChanged, this, [this](const QString&) {
        ScanNow();
    });
    connect(m_fileSystemWatcher, &QFileSystemWatcher::fileChanged, this, [this](const QString&) {
        ScanNow();
    });
}

void CFileMonitor::SetScanIntervalMs(int scanIntervalMs)
{
    if (scanIntervalMs <= 0)
    {
        return;
    }

    m_scanIntervalMs = scanIntervalMs;
    m_scanTimer->setInterval(m_scanIntervalMs);
}

int CFileMonitor::ScanIntervalMs() const
{
    return m_scanIntervalMs;
}

void CFileMonitor::AddDirectory(const QString& directoryPath)
{
    const QString normalizedPath = QDir::cleanPath(QDir(directoryPath).absolutePath());

    if (!QDir(normalizedPath).exists())
    {
        return;
    }

    if (m_monitoredDirectories.contains(normalizedPath))
    {
        return;
    }

    m_monitoredDirectories.push_back(normalizedPath);
    RefreshWatchers();
    m_fileSnapshots = CaptureSnapshot();
}

void CFileMonitor::RemoveDirectory(const QString& directoryPath)
{
    const QString normalizedPath = QDir::cleanPath(QDir(directoryPath).absolutePath());
    m_monitoredDirectories.removeAll(normalizedPath);
    RefreshWatchers();
    m_fileSnapshots = CaptureSnapshot();
}

QStringList CFileMonitor::MonitoredDirectories() const
{
    return m_monitoredDirectories;
}

void CFileMonitor::Start()
{
    RefreshWatchers();
    m_fileSnapshots = CaptureSnapshot();
    m_scanTimer->start();
}

void CFileMonitor::Stop()
{
    m_scanTimer->stop();
}

void CFileMonitor::ScanNow()
{
    const QHash<QString, SFileSnapshot> currentSnapshots = CaptureSnapshot();

    for (auto it = currentSnapshots.constBegin(); it != currentSnapshots.constEnd(); ++it)
    {
        const auto existingIt = m_fileSnapshots.constFind(it.key());

        if (existingIt == m_fileSnapshots.constEnd())
        {
            emit fileDetected(it.key(), FileChangeType::kAdded);
            continue;
        }

        if ((existingIt->fileSize != it.value().fileSize) ||
            (existingIt->lastModified != it.value().lastModified))
        {
            emit fileDetected(it.key(), FileChangeType::kModified);
        }
    }

    for (auto it = m_fileSnapshots.constBegin(); it != m_fileSnapshots.constEnd(); ++it)
    {
        if (!currentSnapshots.contains(it.key()))
        {
            emit fileDetected(it.key(), FileChangeType::kRemoved);
        }
    }

    m_fileSnapshots = currentSnapshots;
    RefreshWatchers();
}

void CFileMonitor::RefreshWatchers()
{
    const QStringList existingDirectories = m_fileSystemWatcher->directories();

    if (!existingDirectories.isEmpty())
    {
        m_fileSystemWatcher->removePaths(existingDirectories);
    }

    QStringList watchDirectories;

    for (const QString& rootPath : m_monitoredDirectories)
    {
        watchDirectories.append(CollectDirectories(rootPath));
    }

    watchDirectories.removeDuplicates();

    if (!watchDirectories.isEmpty())
    {
        m_fileSystemWatcher->addPaths(watchDirectories);
    }
}

QHash<QString, CFileMonitor::SFileSnapshot> CFileMonitor::CaptureSnapshot() const
{
    QHash<QString, SFileSnapshot> fileSnapshots;

    for (const QString& rootPath : m_monitoredDirectories)
    {
        QDirIterator fileIterator(
            rootPath,
            QDir::Files | QDir::NoSymLinks | QDir::Readable,
            QDirIterator::Subdirectories);

        while (fileIterator.hasNext())
        {
            const QString filePath = fileIterator.next();
            const QFileInfo fileInfo(filePath);

            SFileSnapshot fileSnapshot;
            fileSnapshot.lastModified = fileInfo.lastModified();
            fileSnapshot.fileSize = fileInfo.size();
            fileSnapshots.insert(filePath, fileSnapshot);
        }
    }

    return fileSnapshots;
}

QStringList CFileMonitor::CollectDirectories(const QString& rootPath) const
{
    QStringList directories;

    if (!QDir(rootPath).exists())
    {
        return directories;
    }

    directories.push_back(QDir::cleanPath(QDir(rootPath).absolutePath()));

    QDirIterator directoryIterator(
        rootPath,
        QDir::Dirs | QDir::NoDotAndDotDot | QDir::Readable,
        QDirIterator::Subdirectories);

    while (directoryIterator.hasNext())
    {
        directories.push_back(QDir::cleanPath(directoryIterator.next()));
    }

    return directories;
}
} // namespace dlp_client
