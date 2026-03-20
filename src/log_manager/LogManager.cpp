// 

#include "log_manager/LogManager.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include "common/JsonUtils.h"

namespace dlp_client
{
void CLogManager::Clear()
{
    m_logRecords.clear();
}

void CLogManager::AppendLog(const SLogRecord& logRecord)
{
    m_logRecords.push_back(logRecord);
}

QVector<SLogRecord> CLogManager::AllLogs() const
{
    return m_logRecords;
}

QVector<SLogRecord> CLogManager::QueryLogs(const QString& keyword, const QString& ruleId) const
{
    QVector<SLogRecord> filteredLogs;

    for (const SLogRecord& logRecord : m_logRecords)
    {
        const bool matchesKeyword = keyword.trimmed().isEmpty() ||
            logRecord.filePath.contains(keyword, Qt::CaseInsensitive) ||
            logRecord.ruleName.contains(keyword, Qt::CaseInsensitive) ||
            logRecord.matchedText.contains(keyword, Qt::CaseInsensitive);

        const bool matchesRuleId = ruleId.trimmed().isEmpty() || (logRecord.ruleId == ruleId);

        if (matchesKeyword && matchesRuleId)
        {
            filteredLogs.push_back(logRecord);
        }
    }

    return filteredLogs;
}

bool CLogManager::SaveToFile(const QString& filePath) const
{
    QFile file(filePath);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        return false;
    }

    const QJsonDocument jsonDocument = CJsonUtils::BuildLogDocument(m_logRecords);
    file.write(jsonDocument.toJson(QJsonDocument::Indented));
    return true;
}

bool CLogManager::LoadFromFile(const QString& filePath)
{
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly))
    {
        return false;
    }

    QJsonParseError jsonParseError;
    const QJsonDocument jsonDocument = QJsonDocument::fromJson(file.readAll(), &jsonParseError);

    if (jsonParseError.error != QJsonParseError::NoError || !jsonDocument.isObject())
    {
        return false;
    }

    const QJsonArray jsonArray = jsonDocument.object().value(QStringLiteral("logs")).toArray();
    m_logRecords.clear();
    m_logRecords.reserve(jsonArray.size());

    for (const QJsonValue& jsonValue : jsonArray)
    {
        if (!jsonValue.isObject())
        {
            continue;
        }

        m_logRecords.push_back(CJsonUtils::ToLogRecord(jsonValue.toObject()));
    }

    return true;
}

int CLogManager::Count() const
{
    return m_logRecords.size();
}
} // namespace dlp_client
