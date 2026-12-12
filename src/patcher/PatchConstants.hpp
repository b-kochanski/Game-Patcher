#pragma once

#include <QString>

struct TPatchFile
{
    QString localPath;
    QString path;
    QString sha256;
    qint64 size;
};

enum EDownloadType
{
    DOWNLOAD_MANIFEST,
    DOWNLOAD_FILE,
};

// Move it to separated Config.hpp //
// ----------------------------- USER CONFIGURE ----------------------------- //
// ------- Set up this variables with your server address, paths, etc ------- //
// ----------------------------- USER CONFIGURE ----------------------------- //
const static QString m_ServerAddr = "http://127.0.0.1:8000"; // HTTP Server Address
const static QString m_ManifestPath = m_ServerAddr + "/manifest.json"; // Manifest File-Path
const static QString m_FilesDirectory = "demo/game"; // Local files-directory that gona be updated/patched.