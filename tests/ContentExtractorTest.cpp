// 

#include <QFile>
#include <QTemporaryDir>
#include <gtest/gtest.h>

#include "content_extractor/ContentExtractor.h"

TEST(ContentExtractorTest, ExtractTextFromFileReturnsNormalizedText)
{
    QTemporaryDir temporaryDir;
    ASSERT_TRUE(temporaryDir.isValid());

    const QString filePath = temporaryDir.path() + QStringLiteral("/Sample.txt");
    QFile file(filePath);
    ASSERT_TRUE(file.open(QIODevice::WriteOnly | QIODevice::Text));
    file.write("hello\r\nsecret");
    file.close();

    const dlp_client::CContentExtractor contentExtractor;
    const QString extractedText = contentExtractor.ExtractTextFromFile(filePath);

    EXPECT_EQ(extractedText, QStringLiteral("hello\nsecret"));
}

TEST(ContentExtractorTest, IsProbablyTextDataRejectsBinaryContent)
{
    const dlp_client::CContentExtractor contentExtractor;
    const QByteArray binaryData("abc\0def", 7);
    EXPECT_FALSE(contentExtractor.IsProbablyTextData(binaryData));
}

TEST(ContentExtractorTest, SupportedSuffixesContainCommonTextExtensions)
{
    const dlp_client::CContentExtractor contentExtractor;
    const QStringList suffixes = contentExtractor.SupportedSuffixes();

    EXPECT_TRUE(suffixes.contains(QStringLiteral("txt")));
    EXPECT_TRUE(suffixes.contains(QStringLiteral("json")));
    EXPECT_TRUE(suffixes.contains(QStringLiteral("md")));
}
