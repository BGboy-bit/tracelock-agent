#ifndef RULEENGINE_H
#define RULEENGINE_H

#include "types.h"

#include <QHash>
#include <QJsonArray>
#include <QRegularExpression>
#include <QVector>

class RuleEngine
{
public:
    bool loadFromFile(const QString &filePath, QString *error = nullptr);
    bool loadFromArray(const QJsonArray &array, QString *error = nullptr);
    bool saveToFile(const QString &filePath, QString *error = nullptr) const;

    void setRules(const QVector<RuleItem> &rules);
    QVector<RuleItem> rules() const;
    QJsonArray toJsonArray() const;

    QVector<DetectionHit> match(const QString &content, int maxHitsPerRule = 3) const;
    int activeRuleCount() const;

private:
    void rebuildPatterns();

    QVector<RuleItem> m_rules;
    QHash<QString, QRegularExpression> m_compiledPatterns;
};

#endif // RULEENGINE_H
