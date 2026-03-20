#include "logmanager.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSaveFile>

namespace {

QString csvEscape(const QString &text)
{
    QString escaped = text;
    escaped.replace('"', "\"\"");
    return QStringLiteral("\"%1\"").arg(escaped);
}

}

void LogManager::setFilePath(const QString &filePath)
{
    m_filePath = filePath;
}

QString LogManager::filePath() const
{
    return m_filePath;
}

bool LogManager::load(QString *error)
{
    m_events.clear();

    QFile file(m_filePath);
    if (!file.exists()) {
        return true;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        if (error) {
            *error = QStringLiteral("Failed to open log file");
        }
        return false;
    }

    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isArray()) {
        if (error) {
            *error = QStringLiteral("Log file must be a JSON array");
        }
        return false;
    }

    const QJsonArray array = doc.array();
    for (const QJsonValue &value : array) {
        if (value.isObject()) {
            m_events.append(eventFromJson(value.toObject()));
        }
    }
    return true;
}

bool LogManager::save(QString *error) const
{
    if (m_filePath.trimmed().isEmpty()) {
        if (error) {
            *error = QStringLiteral("Log file path is empty");
        }
        return false;
    }

    QDir().mkpath(QFileInfo(m_filePath).absolutePath());

    QJsonArray array;
    for (const DetectionEvent &event : m_events) {
        array.append(eventToJson(event));
    }

    QSaveFile file(m_filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        if (error) {
            *error = QStringLiteral("Failed to write log file");
        }
        return false;
    }

    file.write(QJsonDocument(array).toJson(QJsonDocument::Indented));
    if (!file.commit()) {
        if (error) {
            *error = QStringLiteral("Failed to commit log file");
        }
        return false;
    }
    return true;
}

void LogManager::append(const DetectionEvent &event)
{
    m_events.prepend(event);
    QString ignoredError;
    save(&ignoredError);
}

QVector<DetectionEvent> LogManager::events() const
{
    return m_events;
}

void LogManager::markReported(const QString &eventId, bool reported)
{
    for (DetectionEvent &event : m_events) {
        if (event.id == eventId) {
            event.reported = reported;
            break;
        }
    }
    QString ignoredError;
    save(&ignoredError);
}

bool LogManager::exportCsv(const QString &filePath, QString *error) const
{
    QSaveFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        if (error) {
            *error = QStringLiteral("Failed to export CSV");
        }
        return false;
    }

    QByteArray csv;
    csv.append("Time,FileName,FilePath,RuleName,Severity,Category,MatchedText,Action,Reported,ClientId,HostName\n");
    for (const DetectionEvent &event : m_events) {
        const QString line = QStringLiteral("%1,%2,%3,%4,%5,%6,%7,%8,%9,%10,%11\n")
                                 .arg(csvEscape(event.time))
                                 .arg(csvEscape(event.fileName))
                                 .arg(csvEscape(event.filePath))
                                 .arg(csvEscape(event.ruleName))
                                 .arg(csvEscape(event.severity))
                                 .arg(csvEscape(event.category))
                                 .arg(csvEscape(event.matchedText))
                                 .arg(csvEscape(event.action))
                                 .arg(csvEscape(event.reported ? "Yes" : "No"))
                                 .arg(csvEscape(event.clientId))
                                 .arg(csvEscape(event.hostName));
        csv.append(line.toUtf8());
    }

    file.write(csv);
    if (!file.commit()) {
        if (error) {
            *error = QStringLiteral("Failed to commit CSV");
        }
        return false;
    }
    return true;
}
