#ifndef TYPES_H
#define TYPES_H

#include <QJsonObject>
#include <QString>
#include <QUuid>

struct RuleItem {
    QString id;
    QString name;
    QString pattern;
    QString severity;
    QString category;
    QString description;
    bool enabled = true;
    bool valid = false;
};

struct DetectionHit {
    QString ruleId;
    QString ruleName;
    QString severity;
    QString category;
    QString matchedText;
    QString excerpt;
};

struct DetectionEvent {
    QString id;
    QString time;
    QString filePath;
    QString fileName;
    QString ruleId;
    QString ruleName;
    QString severity;
    QString category;
    QString matchedText;
    QString excerpt;
    QString action;
    QString clientId;
    QString hostName;
    bool reported = false;
};

inline QString createUuidString()
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

inline QJsonObject ruleToJson(const RuleItem &rule)
{
    QJsonObject obj;
    obj.insert("id", rule.id);
    obj.insert("name", rule.name);
    obj.insert("pattern", rule.pattern);
    obj.insert("severity", rule.severity);
    obj.insert("category", rule.category);
    obj.insert("description", rule.description);
    obj.insert("enabled", rule.enabled);
    return obj;
}

inline RuleItem ruleFromJson(const QJsonObject &obj)
{
    RuleItem rule;
    rule.id = obj.value("id").toString();
    rule.name = obj.value("name").toString();
    rule.pattern = obj.value("pattern").toString();
    rule.severity = obj.value("severity").toString();
    rule.category = obj.value("category").toString();
    rule.description = obj.value("description").toString();
    rule.enabled = obj.value("enabled").toBool(true);
    return rule;
}

inline QJsonObject eventToJson(const DetectionEvent &event)
{
    QJsonObject obj;
    obj.insert("id", event.id);
    obj.insert("time", event.time);
    obj.insert("filePath", event.filePath);
    obj.insert("fileName", event.fileName);
    obj.insert("ruleId", event.ruleId);
    obj.insert("ruleName", event.ruleName);
    obj.insert("severity", event.severity);
    obj.insert("category", event.category);
    obj.insert("matchedText", event.matchedText);
    obj.insert("excerpt", event.excerpt);
    obj.insert("action", event.action);
    obj.insert("clientId", event.clientId);
    obj.insert("hostName", event.hostName);
    obj.insert("reported", event.reported);
    return obj;
}

inline DetectionEvent eventFromJson(const QJsonObject &obj)
{
    DetectionEvent event;
    event.id = obj.value("id").toString();
    event.time = obj.value("time").toString();
    event.filePath = obj.value("filePath").toString();
    event.fileName = obj.value("fileName").toString();
    event.ruleId = obj.value("ruleId").toString();
    event.ruleName = obj.value("ruleName").toString();
    event.severity = obj.value("severity").toString();
    event.category = obj.value("category").toString();
    event.matchedText = obj.value("matchedText").toString();
    event.excerpt = obj.value("excerpt").toString();
    event.action = obj.value("action").toString();
    event.clientId = obj.value("clientId").toString();
    event.hostName = obj.value("hostName").toString();
    event.reported = obj.value("reported").toBool(false);
    return event;
}

#endif // TYPES_H
