#ifndef CONTENTEXTRACTOR_H
#define CONTENTEXTRACTOR_H

#include <QString>
#include <QStringList>

class ContentExtractor
{
public:
    ContentExtractor();

    void setSupportedExtensions(const QStringList &extensions);
    QStringList supportedExtensions() const;

    void setMaxReadBytes(int bytes);
    int maxReadBytes() const;

    bool isSupported(const QString &filePath) const;
    QString extract(const QString &filePath, QString *error = nullptr) const;

private:
    QStringList m_supportedExtensions;
    int m_maxReadBytes = 256 * 1024;
};

#endif // CONTENTEXTRACTOR_H
