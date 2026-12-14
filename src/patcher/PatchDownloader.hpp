#pragma once

#include <QObject>
#include <QUrl>
#include <QNetworkAccessManager>

#include "PatchConstants.hpp"

class CPatchDownloader : public QObject
{
    Q_OBJECT;

public:
    CPatchDownloader(QObject* object = nullptr);

    void Download(const QUrl & url, EDownloadType downloadType);

signals:
    void OnSuccess(const QUrl& url, EDownloadType downloadType, const QByteArray& data);
    void OnFailed(const QString & message);
    void OnFileProgress(double bytesReceived, double bytesTotal);

private:
    QNetworkAccessManager m_NetworkManager;

};
