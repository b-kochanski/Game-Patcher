#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QDir>
#include "PatchController.hpp"
#include "PatchVerifier.hpp"

CPatchController::CPatchController(QObject* parent) : QObject(parent)
{
    connect(&m_Downloader, &CPatchDownloader::OnSuccess, this, [this](const QByteArray& data)
    {
        const auto document = QJsonDocument::fromJson(data);
        const auto manifest = document.object();
        const auto version = manifest.value(QStringLiteral("version")).toString();
        const auto files = manifest.value(QStringLiteral("files"));

        if (version.isEmpty() || !files.isArray())
        {
            m_Status = QStringLiteral("Wrong Manifest");
        }

        const auto entries = files.toArray();
        const QDir gameDirectory(QStringLiteral("demo/game")); // dont-forget to setup it in config

        QStringList downloadList;

        for (const auto& entry : entries)
        {
            const auto file = entry.toObject();
            const auto path = file.value(QStringLiteral("path")).toString();
            const auto size = file.value(QStringLiteral("size")).toInteger(-1);
            const auto sha256 = file.value(QStringLiteral("sha256")).toString();

            // make separate method to verify it instead of 3 if states
            if (path.isEmpty())
            {
                m_Status = QStringLiteral("Wrong Manifest: missing file path");
                emit OnStatusChanged();
                return;
            }

            if (size < 0)
            {
                m_Status = QStringLiteral("Wrong file %1 size %2")
                            .arg(path)
                            .arg(size);
                emit OnStatusChanged();
                return;
            }

            if (sha256.size() != 64)
            {
                m_Status = QStringLiteral("Wrong SHA for file: %1")
                               .arg(path);
                emit OnStatusChanged();
                return;
            }

            const auto localPath = gameDirectory.filePath(path);
            if (!CPatchVerifier::IsMatching(localPath, sha256, size))
            {
                downloadList.append(path);
            }

            qInfo() << "File in manifest:" << path;
        }

        m_FilesToDownload = downloadList;
        m_Status = QStringLiteral("Version: %1 - Files to download: %2")
                       .arg(version)
                       .arg(m_FilesToDownload.size());

        emit OnUpdateAvaliable();
        emit OnStatusChanged();
    });

    connect(&m_Downloader, &CPatchDownloader::OnFailed, this, [this](const QString& message)
    {
        m_Status = QStringLiteral("Download Failed: ") + message;
        emit OnStatusChanged();
    });
}

QString CPatchController::GetStatus() const
{
    return m_Status;
}

bool CPatchController::IsUpdateAvaliable() const
{
    return m_FilesToDownload.size() > 0;
}

void CPatchController::ClickVerify()
{
    m_FilesToDownload.clear();
    emit OnUpdateAvaliable();

    m_Status = QStringLiteral("Verifing files..");
    emit OnStatusChanged();

   m_Downloader.Download(QUrl(QStringLiteral("http://127.0.0.1:8000/manifest.json"))); // dont-forget to setup it in config
}

void CPatchController::ClickUpdate()
{
    m_Status = QStringLiteral("Updating..");
    emit OnStatusChanged();
}

