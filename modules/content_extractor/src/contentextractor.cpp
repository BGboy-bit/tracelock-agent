#include "contentextractor.h"

#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>

ContentExtractor::ContentExtractor()
{
    m_supportedExtensions = {
        "txt", "log", "csv", "json", "xml", "ini", "md",
        "cpp", "h", "hpp", "c", "py", "java", "js", "ts",
        "html", "css", "sql", "yaml", "yml"
    };
}

void ContentExtractor::setSupportedExtensions(const QStringList &extensions)
{
    QStringList normalized;
    for (const QString &item : extensions) {
        const QString ext = item.trimmed().toLower().remove('.');
        if (!ext.isEmpty() && !normalized.contains(ext)) {
            normalized.append(ext);
        }
    }
    if (!normalized.isEmpty()) {
        m_supportedExtensions = normalized;
    }
}

QStringList ContentExtractor::supportedExtensions() const
{
    return m_supportedExtensions;
}

void ContentExtractor::setMaxReadBytes(int bytes)
{
    if (bytes > 1024) {
        m_maxReadBytes = bytes;
    }
}

int ContentExtractor::maxReadBytes() const
{
    return m_maxReadBytes;
}

bool ContentExtractor::isSupported(const QString &filePath) const
{
    const QFileInfo info(filePath);
    return m_supportedExtensions.contains(info.suffix().toLower());
}

QString ContentExtractor::extract(const QString &filePath, QString *error) const
{
    if (!isSupported(filePath)) {
        if (error) {
            *error = QStringLiteral("Unsupported file type");
        }
        return {};
    }

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        if (error) {
            *error = QStringLiteral("Failed to open file");
        }
        return {};
    }

    const QByteArray data = file.read(m_maxReadBytes);
    if (data.isEmpty()) {
        if (error) {
            *error = QStringLiteral("File content is empty");
        }
        return {};
    }

    const int nullCount = data.count('\0');
    if (nullCount > data.size() / 12) {
        if (error) {
            *error = QStringLiteral("Binary-like content is not supported in the initial version");
        }
        return {};
    }

    QString text = QString::fromUtf8(data);
    if (text.trimmed().isEmpty()) {
        text = QString::fromLocal8Bit(data);
    }

    text.replace(QRegularExpression(QStringLiteral("[\\x00-\\x08\\x0B\\x0C\\x0E-\\x1F]")), QStringLiteral(" "));
    return text;
}
