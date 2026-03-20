// 

#include "detection_service/DetectionService.h"

namespace dlp_client
{
void CDetectionService::SetRules(const QVector<SRuleDefinition>& ruleDefinitions)
{
    m_ruleDefinitions = ruleDefinitions;
}

QVector<SRuleDefinition> CDetectionService::Rules() const
{
    return m_ruleDefinitions;
}

SDetectionResult CDetectionService::DetectFile(const QString& filePath) const
{
    SDetectionResult detectionResult;
    detectionResult.filePath = filePath;
    detectionResult.extractedText = m_contentExtractor.ExtractTextFromFile(filePath);

    if (detectionResult.extractedText.isEmpty())
    {
        return detectionResult;
    }

    detectionResult.ruleMatches = m_ruleEngine.MatchText(detectionResult.extractedText, m_ruleDefinitions);
    detectionResult.hasSensitiveContent = !detectionResult.ruleMatches.isEmpty();
    return detectionResult;
}

QVector<SLogRecord> CDetectionService::BuildLogRecords(const SDetectionResult& detectionResult, const QString& clientId) const
{
    QVector<SLogRecord> logRecords;
    logRecords.reserve(detectionResult.ruleMatches.size());

    for (const SRuleMatch& ruleMatch : detectionResult.ruleMatches)
    {
        SLogRecord logRecord;
        logRecord.timestamp = QDateTime::currentDateTimeUtc();
        logRecord.filePath = detectionResult.filePath;
        logRecord.ruleId = ruleMatch.ruleId;
        logRecord.ruleName = ruleMatch.ruleName;
        logRecord.matchedText = ruleMatch.matchedText;
        logRecord.riskLevel = ruleMatch.riskLevel;
        logRecord.clientId = clientId;
        logRecords.push_back(logRecord);
    }

    return logRecords;
}
} // namespace dlp_client
