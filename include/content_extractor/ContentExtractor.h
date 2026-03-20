/*******************************************************************************
 * 
 *
 * @file ContentExtractor.h
 * @brief 定义文件内容提取器。
 *
 * @version 0.0.1
 * @author junzhe.zhu
 * @email
 * @date 2026-03-20
 *
 *******************************************************************************/

#ifndef QT_CLIENT_CONTENT_EXTRACTOR_CONTENT_EXTRACTOR_H
#define QT_CLIENT_CONTENT_EXTRACTOR_CONTENT_EXTRACTOR_H

#include <QByteArray>
#include <QString>
#include <QStringList>

namespace dlp_client
{
/**
 * @class CContentExtractor
 * @brief 负责从文本文件中提取可检测内容。
 */
class CContentExtractor
{
public:
    /**
     * @brief 提取文件中的文本内容。
     *
     * @param[in] filePath 文件路径。
     * @return 提取结果。无法提取时返回空字符串。
     */
    QString ExtractTextFromFile(const QString& filePath) const;

    /**
     * @brief 归一化文本。
     *
     * @param[in] rawText 原始文本。
     * @return 归一化后的文本。
     */
    QString NormalizeText(const QString& rawText) const;

    /**
     * @brief 判断字节流是否可能为文本。
     *
     * @param[in] fileData 文件字节流。
     * @return 可能为文本时返回 true。
     */
    bool IsProbablyTextData(const QByteArray& fileData) const;

    /**
     * @brief 返回默认支持的文本后缀。
     *
     * @return 后缀列表。
     */
    QStringList SupportedSuffixes() const;

private:
    QString DecodeText(const QByteArray& fileData) const;
};
} // namespace dlp_client

#endif // QT_CLIENT_CONTENT_EXTRACTOR_CONTENT_EXTRACTOR_H
