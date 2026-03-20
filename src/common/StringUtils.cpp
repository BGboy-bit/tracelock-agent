// 

#include "common/StringUtils.h"

namespace dlp_client
{
QString CStringUtils::NormalizeNewlines(const QString& text)
{
    QString normalizedText = text;
    normalizedText.replace(QStringLiteral("\r\n"), QStringLiteral("\n"));
    normalizedText.replace(QLatin1Char('\r'), QLatin1Char('\n'));
    return normalizedText;
}

QString CStringUtils::TrimAndSimplify(const QString& text)
{
    const QString normalizedText = NormalizeNewlines(text);
    return normalizedText.simplified();
}

QString CStringUtils::ElideMiddle(const QString& text, int maxLength)
{
    if (maxLength <= 0)
    {
        return QString();
    }

    if (text.size() <= maxLength)
    {
        return text;
    }

    if (maxLength <= 3)
    {
        return text.left(maxLength);
    }

    const int prefixLength = (maxLength - 3) / 2;
    const int suffixLength = maxLength - 3 - prefixLength;

    return text.left(prefixLength) + QStringLiteral("...") + text.right(suffixLength);
}

QString CStringUtils::EscapeForDisplay(const QString& text)
{
    return NormalizeNewlines(text.toHtmlEscaped());
}

bool CStringUtils::ContainsNullByte(const QByteArray& data)
{
    return data.contains('\0');
}
} // namespace dlp_client
