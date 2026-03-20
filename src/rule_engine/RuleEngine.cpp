// 

#include "rule_engine/RuleEngine.h"

namespace dlp_client
{
QVector<SRuleMatch> CRuleEngine::MatchText(const QString& text, const QVector<SRuleDefinition>& ruleDefinitions) const
{
    QVector<SRuleMatch> ruleMatches;

    for (const SRuleDefinition& ruleDefinition : ruleDefinitions)
    {
        if (!ruleDefinition.isEnabled || ruleDefinition.pattern.trimmed().isEmpty())
        {
            continue;
        }

        const QRegularExpression expression = BuildExpression(ruleDefinition);

        if (!expression.isValid())
        {
            continue;
        }

        QRegularExpressionMatchIterator matchIterator = expression.globalMatch(text);

        while (matchIterator.hasNext())
        {
            const QRegularExpressionMatch expressionMatch = matchIterator.next();

            SRuleMatch ruleMatch;
            ruleMatch.ruleId = ruleDefinition.id;
            ruleMatch.ruleName = ruleDefinition.name;
            ruleMatch.matchedText = expressionMatch.captured(0);
            ruleMatch.startIndex = expressionMatch.capturedStart(0);
            ruleMatch.length = expressionMatch.capturedLength(0);
            ruleMatch.riskLevel = ruleDefinition.riskLevel;
            ruleMatches.push_back(ruleMatch);
        }
    }

    return ruleMatches;
}

bool CRuleEngine::HasSensitiveContent(const QString& text, const QVector<SRuleDefinition>& ruleDefinitions) const
{
    return !MatchText(text, ruleDefinitions).isEmpty();
}

QRegularExpression CRuleEngine::BuildExpression(const SRuleDefinition& ruleDefinition) const
{
    QString expressionText = ruleDefinition.pattern;

    if (ruleDefinition.isWholeWord)
    {
        expressionText = QStringLiteral(R"(\b(?:%1)\b)").arg(ruleDefinition.pattern);
    }

    QRegularExpression::PatternOptions patternOptions = QRegularExpression::UseUnicodePropertiesOption;

    if (!ruleDefinition.isCaseSensitive)
    {
        patternOptions |= QRegularExpression::CaseInsensitiveOption;
    }

    return QRegularExpression(expressionText, patternOptions);
}
} // namespace dlp_client
