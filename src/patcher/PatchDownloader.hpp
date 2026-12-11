#pragma once

#include <QObject>
#include <QUrl>
#include <QNetworkAccessManager>

class CPatchDownloader : public QObject
{
    Q_OBJECT;

public:
    CPatchDownloader(QObject* object = nullptr);

    void Download(const QUrl & url);

signals:
    void Success(const QByteArray& data);
    void Failed(const QString & message);

private:
    QNetworkAccessManager m_NetworkManager;

};
