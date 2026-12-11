#pragma once

#include <QObject>
#include <QString>
#include <QStringList>

#include "src/patcher/PatchDownloader.hpp"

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
        QString m_Status = QString("Waiting");
        QStringList m_FilesToDownload;
        CPatchDownloader m_Downloader;
};
