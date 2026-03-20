// 

#include <gtest/gtest.h>

#include "common/StringUtils.h"

TEST(StringUtilsTest, NormalizeNewlinesConvertsDifferentLineEndings)
{
    const QString rawText = QStringLiteral("line1\r\nline2\rline3\nline4");
    const QString normalizedText = dlp_client::CStringUtils::NormalizeNewlines(rawText);
    EXPECT_EQ(normalizedText, QStringLiteral("line1\nline2\nline3\nline4"));
}

TEST(StringUtilsTest, TrimAndSimplifyCompressesWhitespaces)
{
    const QString rawText = QStringLiteral("  alpha \n  beta\t\t gamma  ");
    const QString simplifiedText = dlp_client::CStringUtils::TrimAndSimplify(rawText);
    EXPECT_EQ(simplifiedText, QStringLiteral("alpha beta gamma"));
}

TEST(StringUtilsTest, ElideMiddleShortensLongText)
{
    const QString rawText = QStringLiteral("1234567890");
    const QString elidedText = dlp_client::CStringUtils::ElideMiddle(rawText, 7);
    EXPECT_EQ(elidedText, QStringLiteral("12...90"));
}

TEST(StringUtilsTest, ContainsNullByteDetectsBinaryLikeData)
{
    const QByteArray binaryData("ab\0cd", 5);
    EXPECT_TRUE(dlp_client::CStringUtils::ContainsNullByte(binaryData));
    EXPECT_FALSE(dlp_client::CStringUtils::ContainsNullByte(QByteArray("hello")));
}
