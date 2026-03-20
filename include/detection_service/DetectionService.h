/*******************************************************************************
 * 
 *
 * @file DetectionService.h
 * @brief 定义检测组合服务。
 *
 * @version 0.0.1
 * @author junzhe.zhu
 * @email
 * @date 2026-03-20
 *
 *******************************************************************************/

#ifndef QT_CLIENT_DETECTION_SERVICE_DETECTION_SERVICE_H
#define QT_CLIENT_DETECTION_SERVICE_DETECTION_SERVICE_H

#include <QString>
#include <QVector>

#include "common/Types.h"
#include "content_extractor/ContentExtractor.h"
#include "rule_engine/RuleEngine.h"

namespace dlp_client
{
/**
 * @class CDetectionService
 * @brief 组合内容提取与规则引擎，完成单文件检测。
 */
class CDetectionService
{
public:
    CDetectionService() = default;

    /**
     * @brief 设置规则列表。
     *
     * @param[in] ruleDefinitions 规则列表。
     */
    void SetRules(const QVector<SRuleDefinition>& ruleDefinitions);

    /**
     * @brief 返回当前规则列表。
     *
     * @return 规则列表。
     */
    QVector<SRuleDefinition> Rules() const;

    /**
     * @brief 检测单个文件。
     *
     * @param[in] filePath 文件路径。
     * @return 检测结果。
     */
    SDetectionResult DetectFile(const QString& filePath) const;

    /**
     * @brief 将检测结果转换为日志列表。
     *
     * @param[in] detectionResult 检测结果。
     * @param[in] clientId 客户端标识。
     * @return 日志列表。
     */
    QVector<SLogRecord> BuildLogRecords(const SDetectionResult& detectionResult, const QString& clientId) const;

private:
    CContentExtractor m_contentExtractor;          ///< 内容提取器。
    CRuleEngine m_ruleEngine;                      ///< 匹配引擎。
    QVector<SRuleDefinition> m_ruleDefinitions;    ///< 当前规则集。
};
} // namespace dlp_client

#endif // QT_CLIENT_DETECTION_SERVICE_DETECTION_SERVICE_H
