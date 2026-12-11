#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include "PatchController.hpp"

CPatchController::CPatchController(QObject* parent) : QObject(parent)
{
    connect(&m_Downloader, &CPatchDownloader::Success, this, [this](const QByteArray& data)
    {
        //m_Status = QStringLiteral("Download Successfull");
        const auto document = QJsonDocument::fromJson(data);
        const auto manifest = document.object();
        const auto version = manifest.value(QStringLiteral("version")).toString();
        const auto files = manifest.value(QStringLiteral("files"));

        if (version.isEmpty() || !files.isArray())
        {
            m_Status = QStringLiteral("Wrong Manifest");
        }
        else
        {
            m_Status = QStringLiteral("Version: %1 - Files: %2")
                           .arg(version)
                           .arg(files.toArray().size());
        }

        const auto entries = files.toArray();
        for (const auto& entry : entries)
        {
            const auto file = entry.toObject();
            const auto path = file.value(QStringLiteral("path")).toString();
            const auto size = file.value(QStringLiteral("size")).toInteger(-1);
            const auto sha256 = file.value(QStringLiteral("sha256")).toString();

            if (path.isEmpty())
            {
                m_Status = QStringLiteral("Wrong Manifest: missing file path");
                emit StatusChanged();
                return;
            }

            if (size < 0)
            {
                m_Status = QStringLiteral("Wrong file %1 size %2")
                            .arg(path)
                            .arg(size);
                emit StatusChanged();
                return;
            }

            if (sha256.size() != 64)
            {
                m_Status = QStringLiteral("Wrong SHA for file: %1")
                               .arg(path);
                emit StatusChanged();
                return;
            }

            qInfo() << "File in manifest:" << path;
        }

        emit StatusChanged();
    });

    connect(&m_Downloader, &CPatchDownloader::Failed, this, [this](const QString& message)
    {
        m_Status = QStringLiteral("Download Failed: ") + message;
        emit StatusChanged();
    });
}

QString CPatchController::GetStatus() const
{
    return m_Status;
}

void CPatchController::CheckForUpdates()
{
    m_Status = QStringLiteral("Verifing files..");
    emit StatusChanged();

   m_Downloader.Download(QUrl(QStringLiteral("http://127.0.0.1:8000/manifest.json")));
}

