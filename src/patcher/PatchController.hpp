#pragma once

#include <QObject>
#include <QString>
#include <QStringList>

#include "PatchConstants.hpp"
#include "PatchDownloader.hpp"

class CPatchController : public QObject
{
    Q_OBJECT;
    Q_PROPERTY(QString status READ GetStatus NOTIFY OnStatusChanged);
    Q_PROPERTY(bool updateAvaliable READ IsUpdateAvaliable NOTIFY OnUpdateAvaliable);
    Q_PROPERTY(double fileProgress READ GetFileProgress NOTIFY OnProgressChanged);
    Q_PROPERTY(double totalProgress READ GetTotalProgress NOTIFY OnProgressChanged);

    public:
        CPatchController(QObject* object = nullptr);

        double GetFileProgress() const;
        double GetTotalProgress() const;

        QString GetStatus() const;
        bool IsUpdateAvaliable() const;

        Q_INVOKABLE void ClickVerify(); // Button to back-end
        Q_INVOKABLE void ClickUpdate(); // Button to back-end
        Q_INVOKABLE void ClickTestRemove(); // Button to back-end

    signals:
        void OnStatusChanged();
        void OnUpdateAvaliable();
        void OnProgressChanged();

    private:
        void DownloadManifest();
        void DownloadFile(const TPatchFile& patchFile);
        bool SaveFile(const TPatchFile& patchFile, const QByteArray& data);

        void HandleDownload(const QByteArray& data);
        void HandleDownload(const QUrl& url, const QByteArray& data);

    private:
        double m_FileProgress = 0;
        double m_TotalFiles = 0;

        QString m_Status = QString("Waiting");
        QList<TPatchFile> m_FilesToDownload;
        CPatchDownloader m_Downloader;
};
