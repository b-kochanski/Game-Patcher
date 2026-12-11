#include "src/patcher/PatchVerifier.hpp"
#include <QFileInfo>
#include <QFile>
#include <QCryptographicHash>

bool CPatchVerifier::IsMatching(const QString& path, const QString& expectedSHA256, qint64 expectedSize)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return false;

    QCryptographicHash hash(QCryptographicHash::Sha256);
    if (!hash.addData(&file))
        return false;

    return hash.result().toHex() == expectedSHA256.toLatin1().toLower();
}