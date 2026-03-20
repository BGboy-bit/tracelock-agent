// 

#include "content_extractor/ContentExtractor.h"

#include <QFile>
#include "common/StringUtils.h"

namespace dlp_client
{
QString CContentExtractor::ExtractTextFromFile(const QString& filePath) const
{
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly))
    {
        return QString();
    }

    const QByteArray fileData = file.readAll();

    if (fileData.isEmpty())
    {
        return QString();
    }

    if (!IsProbablyTextData(fileData))
    {
        return QString();
    }

    return NormalizeText(DecodeText(fileData));
}

QString CContentExtractor::NormalizeText(const QString& rawText) const
{
    return CStringUtils::NormalizeNewlines(rawText).trimmed();
}

bool CContentExtractor::IsProbablyTextData(const QByteArray& fileData) const
{
    if (fileData.isEmpty())
    {
        return true;
    }

    if (CStringUtils::ContainsNullByte(fileData))
    {
        return false;
    }

    int suspiciousByteCount{0};

    for (const char byteValue : fileData)
    {
        const unsigned char normalizedByte = static_cast<unsigned char>(byteValue);

        if ((normalizedByte < 32U) &&
            (normalizedByte != '\n') &&
            (normalizedByte != '\r') &&
            (normalizedByte != '\t'))
        {
            ++suspiciousByteCount;
        }
    }

    return suspiciousByteCount * 10 < fileData.size();
}

QStringList CContentExtractor::SupportedSuffixes() const
{
    return {
        QStringLiteral("txt"),
        QStringLiteral("log"),
        QStringLiteral("csv"),
        QStringLiteral("json"),
        QStringLiteral("md"),
        QStringLiteral("ini")
    };
}

QString CContentExtractor::DecodeText(const QByteArray& fileData) const
{
    const QString utf8Text = QString::fromUtf8(fileData.constData(), fileData.size());

    if (utf8Text.toUtf8() == fileData)
    {
        return utf8Text;
    }

    return QString::fromLocal8Bit(fileData.constData(), fileData.size());
}
} // namespace dlp_client
