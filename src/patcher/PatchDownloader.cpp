#include "src/patcher/PatchDownloader.hpp"
#include <QDebug>
#include <QNetworkReply>
#include <QNetworkRequest>

CPatchDownloader::CPatchDownloader(QObject* pParent) {};

void CPatchDownloader::Download(const QUrl & url)
{
    auto * pReply = m_NetworkManager.get(QNetworkRequest(url));

    connect(pReply, &QNetworkReply::finished, this, [this, pReply]()
    {
        if (pReply->error() == QNetworkReply::NoError)
        {
            emit Success(pReply->readAll());
        }
        else
        {
            qWarning() << pReply->errorString();
            emit Failed(pReply->errorString());
        }

        pReply->deleteLater();
    });
}