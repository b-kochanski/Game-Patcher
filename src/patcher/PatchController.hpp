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

    public:
        CPatchController(QObject* object = nullptr);

        QString GetStatus() const;
        bool IsUpdateAvaliable() const;

        Q_INVOKABLE void ClickVerify(); // Button to back-end
        Q_INVOKABLE void ClickUpdate(); // Button to back-end

    signals:
        void OnStatusChanged();
        void OnUpdateAvaliable();

    private:
        void DownloadManifest();
        void DownloadFile(const TPatchFile& patchFile);
        bool SaveFile(const TPatchFile& patchFile, const QByteArray& data);

        void HandleDownload(const QByteArray& data);
        void HandleDownload(const QUrl& url, const QByteArray& data);

    private:
        QString m_Status = QString("Waiting");
        QList<TPatchFile> m_FilesToDownload;
        CPatchDownloader m_Downloader;
};
