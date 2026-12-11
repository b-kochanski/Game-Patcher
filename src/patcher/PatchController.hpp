#pragma once

#include <QObject>
#include <QString>

#include "src/patcher/PatchDownloader.hpp"

class CPatchController : public QObject
{
    Q_OBJECT;
    Q_PROPERTY(QString status READ GetStatus NOTIFY StatusChanged);

    public:
        CPatchController(QObject* object = nullptr);

        QString GetStatus() const;

        Q_INVOKABLE void CheckForUpdates();

    signals:
        void StatusChanged();

    private:
        QString m_Status = QString("Waiting");

        CPatchDownloader m_Downloader;
};
