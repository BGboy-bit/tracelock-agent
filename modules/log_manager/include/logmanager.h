#ifndef LOGMANAGER_H
#define LOGMANAGER_H

#include "types.h"

#include <QVector>

class LogManager
{
public:
    void setFilePath(const QString &filePath);
    QString filePath() const;

    bool load(QString *error = nullptr);
    bool save(QString *error = nullptr) const;

    void append(const DetectionEvent &event);
    QVector<DetectionEvent> events() const;
    void markReported(const QString &eventId, bool reported);

    bool exportCsv(const QString &filePath, QString *error = nullptr) const;

private:
    QString m_filePath;
    QVector<DetectionEvent> m_events;
};

#endif // LOGMANAGER_H
