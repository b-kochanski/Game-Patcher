#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDebug>
#include <QDir>
#include <QDirListing>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QStringList>

#include "../../src/patcher/PatchConstants.hpp"

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);

    const QString manifestName = QStringLiteral("manifest.json");
    const QString version = QStringLiteral("0.0.0.0");
    const QDir directory(QDir::current().absoluteFilePath(QStringLiteral("Files")));

    if (!directory.exists() || !directory.isReadable())
    {
        qCritical() << "Cannot read directory:" << directory.absolutePath();
        return 1;
    }

    QStringList paths;
    using Flag = QDirListing::IteratorFlag;
    for (const auto& entry : QDirListing(directory.absolutePath(), Flag::FilesOnly | Flag::Recursive))
    {
        const QString path = directory.relativeFilePath(entry.filePath());
        if (path.compare(manifestName, Qt::CaseInsensitive) != 0)
            paths.append(path);
    }
    paths.sort();

    QJsonArray files;
    for (const QString& path : paths)
    {
        TPatchFile patchFile{};
        patchFile.path = path;
        patchFile.localPath = directory.filePath(path);

        QFile file(patchFile.localPath);
        QCryptographicHash hash(QCryptographicHash::Sha256);
        if (!file.open(QIODevice::ReadOnly) || !hash.addData(&file))
        {
            qCritical() << "Cannot read file:" << patchFile.localPath;
            return 1;
        }

        patchFile.size = file.size();
        patchFile.sha256 = QString::fromLatin1(hash.result().toHex());
        files.append(QJsonObject {
            {QStringLiteral("path"), patchFile.path},
            {QStringLiteral("size"), patchFile.size},
            {QStringLiteral("sha256"), patchFile.sha256}
        });
    }

    const QJsonObject manifest
    {
        {QStringLiteral("version"), version},
        {QStringLiteral("files"), files}
    };

    const QByteArray json = QJsonDocument(manifest).toJson();
    QSaveFile saveFile(directory.filePath(manifestName));
    if (!saveFile.open(QIODevice::WriteOnly) || saveFile.write(json) != json.size() || !saveFile.commit())
    {
        qCritical() << "Cannot save manifest:" << saveFile.errorString();
        return 1;
    }

    qInfo() << "Saved:" << saveFile.fileName() << "| Files:" << files.size();
    return 0;
}