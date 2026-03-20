/*******************************************************************************
 * 
 *
 * @file LogManager.h
 * @brief 定义日志管理器。
 *
 * @version 0.0.1
 * @author junzhe.zhu
 * @email
 * @date 2026-03-20
 *
 *******************************************************************************/

#ifndef QT_CLIENT_LOG_MANAGER_LOG_MANAGER_H
#define QT_CLIENT_LOG_MANAGER_LOG_MANAGER_H

#include <QString>
#include <QVector>

#include "common/Types.h"

namespace dlp_client
{
/**
 * @class CLogManager
 * @brief 管理检测日志的内存存储与持久化。
 */
class CLogManager
{
public:
    /**
     * @brief 清空日志。
     */
    void Clear();

    /**
     * @brief 追加单条日志。
     *
     * @param[in] logRecord 日志记录。
     */
    void AppendLog(const SLogRecord& logRecord);

    /**
     * @brief 返回全部日志。
     *
     * @return 日志列表。
     */
    QVector<SLogRecord> AllLogs() const;

    /**
     * @brief 按条件查询日志。
     *
     * @param[in] keyword 关键字。
     * @param[in] ruleId 规则标识。
     * @return 查询结果。
     */
    QVector<SLogRecord> QueryLogs(const QString& keyword, const QString& ruleId) const;

    /**
     * @brief 将日志保存到文件。
     *
     * @param[in] filePath 文件路径。
     * @return 保存成功返回 true。
     */
    bool SaveToFile(const QString& filePath) const;

    /**
     * @brief 从文件加载日志。
     *
     * @param[in] filePath 文件路径。
     * @return 加载成功返回 true。
     */
    bool LoadFromFile(const QString& filePath);

    /**
     * @brief 返回当前日志数量。
     *
     * @return 日志条数。
     */
    int Count() const;

private:
    QVector<SLogRecord> m_logRecords; ///< 日志缓存。
};
} // namespace dlp_client

#endif // QT_CLIENT_LOG_MANAGER_LOG_MANAGER_H
