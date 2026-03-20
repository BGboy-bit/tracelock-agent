#include "ruleengine.h"

#include <QFile>
#include <QJsonDocument>
#include <QSaveFile>

bool RuleEngine::loadFromFile(const QString &filePath, QString *error)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        if (error) {
            *error = QStringLiteral("Failed to open rule file");
        }
        return false;
    }

    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isArray()) {
        if (error) {
            *error = QStringLiteral("Rule file must be a JSON array");
        }
        return false;
    }

    return loadFromArray(doc.array(), error);
}

bool RuleEngine::loadFromArray(const QJsonArray &array, QString *error)
{
    QVector<RuleItem> loadedRules;
    for (const QJsonValue &value : array) {
        if (!value.isObject()) {
            continue;
        }

        RuleItem rule = ruleFromJson(value.toObject());
        if (rule.id.trimmed().isEmpty()) {
            rule.id = createUuidString();
        }
        if (rule.name.trimmed().isEmpty() || rule.pattern.trimmed().isEmpty()) {
            continue;
        }

        loadedRules.append(rule);
    }

    if (loadedRules.isEmpty()) {
        if (error) {
            *error = QStringLiteral("No valid rules were found");
        }
        return false;
    }

    m_rules = loadedRules;
    rebuildPatterns();
    return true;
}

bool RuleEngine::saveToFile(const QString &filePath, QString *error) const
{
    QSaveFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        if (error) {
            *error = QStringLiteral("Failed to save rule file");
        }
        return false;
    }

    const QJsonDocument doc(toJsonArray());
    file.write(doc.toJson(QJsonDocument::Indented));
    if (!file.commit()) {
        if (error) {
            *error = QStringLiteral("Failed to commit rule file");
        }
        return false;
    }
    return true;
}

void RuleEngine::setRules(const QVector<RuleItem> &rules)
{
    m_rules = rules;
    rebuildPatterns();
}

QVector<RuleItem> RuleEngine::rules() const
{
    return m_rules;
}

QJsonArray RuleEngine::toJsonArray() const
{
    QJsonArray array;
    for (const RuleItem &rule : m_rules) {
        array.append(ruleToJson(rule));
    }
    return array;
}

QVector<DetectionHit> RuleEngine::match(const QString &content, int maxHitsPerRule) const
{
    QVector<DetectionHit> hits;
    for (const RuleItem &rule : m_rules) {
        if (!rule.enabled || !rule.valid) {
            continue;
        }

        const QRegularExpression regex = m_compiledPatterns.value(rule.id);
        if (!regex.isValid()) {
            continue;
        }

        QRegularExpressionMatchIterator iterator = regex.globalMatch(content);
        int hitCount = 0;
        while (iterator.hasNext() && hitCount < maxHitsPerRule) {
            const QRegularExpressionMatch match = iterator.next();
            if (!match.hasMatch()) {
                continue;
            }

            const QString matchedText = match.captured(0).left(96).simplified();
            const int start = qMax(0, match.capturedStart(0) - 24);
            const int length = qMin(120, content.size() - start);
            const QString excerpt = content.mid(start, length).simplified();

            DetectionHit hit;
            hit.ruleId = rule.id;
            hit.ruleName = rule.name;
            hit.severity = rule.severity;
            hit.category = rule.category;
            hit.matchedText = matchedText;
            hit.excerpt = excerpt;
            hits.append(hit);
            ++hitCount;
        }
    }
    return hits;
}

int RuleEngine::activeRuleCount() const
{
    int count = 0;
    for (const RuleItem &rule : m_rules) {
        if (rule.enabled && rule.valid) {
            ++count;
        }
    }
    return count;
}

void RuleEngine::rebuildPatterns()
{
    m_compiledPatterns.clear();

    for (RuleItem &rule : m_rules) {
        const QRegularExpression regex(
            rule.pattern,
            QRegularExpression::UseUnicodePropertiesOption | QRegularExpression::MultilineOption
        );
        rule.valid = regex.isValid();
        m_compiledPatterns.insert(rule.id, regex);
    }
}
