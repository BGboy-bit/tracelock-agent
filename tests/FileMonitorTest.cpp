// 

#include <QFile>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <gtest/gtest.h>

#include "file_monitor/FileMonitor.h"

TEST(FileMonitorTest, AddDirectoryIgnoresInvalidPath)
{
    QTemporaryDir temporaryDir;
    ASSERT_TRUE(temporaryDir.isValid());

    dlp_client::CFileMonitor fileMonitor;
    fileMonitor.AddDirectory(temporaryDir.path() + QStringLiteral("/NoSuchDirectory"));
    EXPECT_TRUE(fileMonitor.MonitoredDirectories().isEmpty());
}

TEST(FileMonitorTest, ScanIntervalCanBeUpdated)
{
    dlp_client::CFileMonitor fileMonitor;
    fileMonitor.SetScanIntervalMs(1500);
    EXPECT_EQ(fileMonitor.ScanIntervalMs(), 1500);
}

TEST(FileMonitorTest, RemoveDirectoryRemovesExistingPath)
{
    QTemporaryDir temporaryDir;
    ASSERT_TRUE(temporaryDir.isValid());

    dlp_client::CFileMonitor fileMonitor;
    fileMonitor.AddDirectory(temporaryDir.path());
    ASSERT_EQ(fileMonitor.MonitoredDirectories().size(), 1);

    fileMonitor.RemoveDirectory(temporaryDir.path());
    EXPECT_TRUE(fileMonitor.MonitoredDirectories().isEmpty());
}

TEST(FileMonitorTest, ScanNowDetectsAddedModifiedAndRemovedFiles)
{
    QTemporaryDir temporaryDir;
    ASSERT_TRUE(temporaryDir.isValid());

    dlp_client::CFileMonitor fileMonitor;
    QSignalSpy signalSpy(&fileMonitor, &dlp_client::CFileMonitor::fileDetected);

    fileMonitor.AddDirectory(temporaryDir.path());
    fileMonitor.Start();
    fileMonitor.Stop();

    const QString filePath = temporaryDir.path() + QStringLiteral("/Sample.txt");
    QFile file(filePath);
    ASSERT_TRUE(file.open(QIODevice::WriteOnly | QIODevice::Text));
    file.write("a");
    file.close();

    fileMonitor.ScanNow();

    ASSERT_EQ(signalSpy.count(), 1);
    QList<QVariant> signalArguments = signalSpy.takeFirst();
    EXPECT_EQ(signalArguments.at(0).toString(), filePath);
    EXPECT_EQ(qvariant_cast<dlp_client::FileChangeType>(signalArguments.at(1)), dlp_client::FileChangeType::kAdded);

    ASSERT_TRUE(file.open(QIODevice::Append | QIODevice::Text));
    file.write("bc");
    file.close();

    fileMonitor.ScanNow();

    ASSERT_EQ(signalSpy.count(), 1);
    signalArguments = signalSpy.takeFirst();
    EXPECT_EQ(qvariant_cast<dlp_client::FileChangeType>(signalArguments.at(1)), dlp_client::FileChangeType::kModified);

    ASSERT_TRUE(QFile::remove(filePath));
    fileMonitor.ScanNow();

    ASSERT_EQ(signalSpy.count(), 1);
    signalArguments = signalSpy.takeFirst();
    EXPECT_EQ(qvariant_cast<dlp_client::FileChangeType>(signalArguments.at(1)), dlp_client::FileChangeType::kRemoved);
}
