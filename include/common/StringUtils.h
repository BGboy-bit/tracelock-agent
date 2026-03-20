/*******************************************************************************
 * 
 *
 * @file StringUtils.h
 * @brief 定义字符串辅助工具。
 *
 * @version 0.0.1
 * @author junzhe.zhu
 * @email
 * @date 2026-03-20
 *
 *******************************************************************************/

#ifndef QT_CLIENT_COMMON_STRING_UTILS_H
#define QT_CLIENT_COMMON_STRING_UTILS_H

#include <QByteArray>
#include <QString>

namespace dlp_client
{
/**
 * @class CStringUtils
 * @brief 提供文本清洗与展示相关的工具方法。
 */
class CStringUtils
{
public:
    /**
     * @brief 统一换行符。
     *
     * @param[in] text 原始文本。
     * @return 统一后的文本。
     */
    static QString NormalizeNewlines(const QString& text);

    /**
     * @brief 去除首尾空白并压缩连续空白字符。
     *
     * @param[in] text 原始文本。
     * @return 规整后的文本。
     */
    static QString TrimAndSimplify(const QString& text);

    /**
     * @brief 对超长文本做中间省略。
     *
     * @param[in] text 原始文本。
     * @param[in] maxLength 最大长度。
     * @return 省略后的文本。
     */
    static QString ElideMiddle(const QString& text, int maxLength);

    /**
     * @brief 对文本做安全转义，便于展示。
     *
     * @param[in] text 原始文本。
     * @return 转义后的文本。
     */
    static QString EscapeForDisplay(const QString& text);

    /**
     * @brief 判断字节流中是否存在空字节。
     *
     * @param[in] data 原始数据。
     * @return 存在空字节返回 true，否则返回 false。
     */
    static bool ContainsNullByte(const QByteArray& data);
};
} // namespace dlp_client

#endif // QT_CLIENT_COMMON_STRING_UTILS_H
