#include <QDebug>
#include <QNetworkReply>
#include <QNetworkRequest>

#include "PatchDownloader.hpp"

CPatchDownloader::CPatchDownloader(QObject* pParent) {};

void CPatchDownloader::Download(const QUrl& url, EDownloadType downloadType)
{
    auto * pReply = m_NetworkManager.get(QNetworkRequest(url));

    if (downloadType == EDownloadType::DOWNLOAD_FILE)
    {
        connect(pReply, &QNetworkReply::downloadProgress, this, &CPatchDownloader::OnFileProgress);
    }

    connect(pReply, &QNetworkReply::finished, this, [this, pReply, url, downloadType]()
    {
        if (pReply->error() == QNetworkReply::NoError)
        {
            emit OnSuccess(url, downloadType, pReply->readAll());
        }
        else
        {
            qWarning() << pReply->errorString();
            emit OnFailed(pReply->errorString());
        }

        pReply->deleteLater();
    });
}