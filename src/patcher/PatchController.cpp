#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QDir>
#include <QTemporaryFile>
#include <QSaveFile>

#include "PatchController.hpp"
#include "PatchVerifier.hpp"

CPatchController::CPatchController(QObject* parent) : QObject(parent)
{
    connect(&m_Downloader, &CPatchDownloader::OnSuccess, this, [this](const QUrl& url, EDownloadType downloadType, const QByteArray& data)
    {
        switch (downloadType)
        {
            case EDownloadType::DOWNLOAD_MANIFEST:
                HandleDownload(data);
                break;

            case EDownloadType::DOWNLOAD_FILE:
                HandleDownload(url, data);
                break;
        }
    });

    connect(&m_Downloader, &CPatchDownloader::OnFailed, this, [this](const QString& message)
    {
        m_Status = QStringLiteral("Download Failed: ") + message;
        emit OnStatusChanged();
        emit OnProgressChanged();
    });

    connect(&m_Downloader, &CPatchDownloader::OnFileProgress, this, [this](const double bytesReceived, const double bytesTotal)
    {
        if (bytesTotal <= 0)
            return;

        m_FileProgress = bytesReceived / bytesTotal;
        emit OnProgressChanged();
    });
}

double CPatchController::GetFileProgress() const
{
    return m_FileProgress;
}

double CPatchController::GetTotalProgress() const
{
    if (m_TotalFiles <= 0)
        return 0;

    const double completeFiles = m_TotalFiles - m_FilesToDownload.size();
    const double currentFile = m_FilesToDownload.isEmpty() ? 0.0 : m_FileProgress;

    return (completeFiles + currentFile) / m_TotalFiles;
}

QString CPatchController::GetStatus() const
{
    return m_Status;
}

bool CPatchController::IsUpdateAvaliable() const
{
    return m_FilesToDownload.size() > 0;
}

void CPatchController::HandleDownload(const QByteArray& data) // Handle manifest dl - prepare file list, verify them, and update status.
{
    const auto document = QJsonDocument::fromJson(data);
    const auto manifest = document.object();
    const auto version = manifest.value(QStringLiteral("version")).toString();
    const auto files = manifest.value(QStringLiteral("files"));

    if (version.isEmpty() || !files.isArray())
    {
        m_Status = QStringLiteral("Wrong Manifest");
        emit OnStatusChanged();
        return;
    }

    const auto entries = files.toArray();
    const QDir gameDirectory(m_FilesDirectory);

    QList<TPatchFile> downloadList;

    for (const auto& entry : entries)
    {
        const auto file = entry.toObject();

        TPatchFile patchFile = {};
        patchFile.path = file.value(QStringLiteral("path")).toString();
        patchFile.sha256 = file.value(QStringLiteral("sha256")).toString();
        patchFile.size = file.value(QStringLiteral("size")).toInteger(-1);
        patchFile.localPath = gameDirectory.filePath(patchFile.path);

        qInfo() << "File in manifest:" << patchFile.path;

        if (!CPatchVerifier::IsProperFile(patchFile))
        {
            qInfo() << "Wrong file in manifest: " << patchFile.path;

            m_Status = QStringLiteral("Wrong File: %1")
                           .arg(patchFile.path);

            emit OnUpdateAvaliable();
            emit OnStatusChanged();
            return;
        }

        if (!CPatchVerifier::IsMatching(patchFile))
        {
            downloadList.append(patchFile);
            qInfo() << "File to download:" << patchFile.path;
        }

    }

    m_FilesToDownload = downloadList;
    m_TotalFiles = m_FilesToDownload.size();
    m_Status = QStringLiteral("Version: %1 - Files to download: %2")
                   .arg(version)
                   .arg(m_FilesToDownload.size());

    emit OnUpdateAvaliable();
    emit OnStatusChanged();
}

void CPatchController::HandleDownload(const QUrl& url, const QByteArray& data) // Handle for a File
{
    if (!IsUpdateAvaliable())
        return;

    const auto& patchFile = m_FilesToDownload.front();
    if (url.path() != QStringLiteral("/") + patchFile.path)
        return;

    QTemporaryFile tempFile;
    if (!tempFile.open() || tempFile.write(data) != data.size())
    {
        m_Status = QStringLiteral("Could not save temp-file");
        emit OnStatusChanged();
        emit OnProgressChanged();
        return;
    }

    const auto tempPath = tempFile.fileName();
    tempFile.close();

    TPatchFile downloadedFile = patchFile;
    downloadedFile.localPath = tempPath;

    if (!CPatchVerifier::IsMatching(downloadedFile))
    {
        qInfo() << "Downloaded file not matching: " << downloadedFile.path;
        m_Status = QStringLiteral("Downloaded file not matching: %1").arg(downloadedFile.path);
        emit OnStatusChanged();
        emit OnProgressChanged();
        return;
    }

    if (SaveFile(patchFile, data))
    {
        qInfo() << "Downloaded file:" << url.path();
        m_Status = QStringLiteral("Downloaded: %1 (%2 Bytes)")
                                .arg(patchFile.path)
                                .arg(data.size());

        m_FilesToDownload.removeFirst(); // Remove from download-list it's ready.
        m_FileProgress = m_FilesToDownload.isEmpty() ? 1.0 : 0.0;

        emit OnUpdateAvaliable();
        emit OnStatusChanged();
        emit OnProgressChanged();
    }

    // Downloading Another File
    if (IsUpdateAvaliable())
    {
        DownloadFile(m_FilesToDownload.front());
        emit OnStatusChanged();
        emit OnProgressChanged();
    }
}

bool CPatchController::SaveFile(const TPatchFile& patchFile, const QByteArray& data)
{
    QSaveFile saveFile(patchFile.localPath);
    if (!saveFile.open(QIODevice::WriteOnly))
    {
        m_Status = QStringLiteral("Cannot open file: %1").arg(patchFile.path);
        emit OnStatusChanged();
        return false;
    }

    if (saveFile.write(data) != data.size())
    {
        m_Status = QStringLiteral("Wrong data size file: %1").arg(patchFile.path);
        emit OnStatusChanged();
        return false;
    }

    if (!saveFile.commit())
    {
        m_Status = QStringLiteral("Cannot replace file: %1").arg(patchFile.path);
        emit OnStatusChanged();
        return false;
    }

    return true;
}

void CPatchController::DownloadManifest() // Request for a Manifest
{
    QUrl url(m_ManifestPath);
    m_Downloader.Download(url, EDownloadType::DOWNLOAD_MANIFEST);
}

void CPatchController::DownloadFile(const TPatchFile& patchFile) // Request for a Files from Manifest
{
    QUrl url(m_ServerAddr);
    url.setPath(QStringLiteral("/") + patchFile.path);

    m_Status = "Downloading: " + patchFile.path;
    emit OnStatusChanged();

    m_Downloader.Download(url, EDownloadType::DOWNLOAD_FILE);
}

// Test Button
void CPatchController::ClickTestRemove()
{
    QDir testDirectory(m_FilesDirectory);
    const auto files = testDirectory.entryList(QDir::Files | QDir::NoSymLinks);

    for (const auto& fileName : files)
    {
        testDirectory.remove(fileName);
    }

    m_FilesToDownload.clear();
    m_FileProgress = 0;
    m_TotalFiles = 0;

    emit OnUpdateAvaliable();
    emit OnProgressChanged();
    emit OnStatusChanged();
}

void CPatchController::ClickVerify()
{
    m_FilesToDownload.clear();
    m_TotalFiles = 0;
    m_FileProgress = 0;

    emit OnUpdateAvaliable();

    m_Status = QStringLiteral("Verifing files..");
    emit OnStatusChanged();

    DownloadManifest();
}

void CPatchController::ClickUpdate()
{
    if (!IsUpdateAvaliable())
        return;

    DownloadFile(m_FilesToDownload.front());
    emit OnStatusChanged();
}

