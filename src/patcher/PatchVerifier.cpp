#include <QFileInfo>
#include <QFile>
#include <QCryptographicHash>

#include "PatchVerifier.hpp"

bool CPatchVerifier::IsMatching(const TPatchFile& patchFile) // Local File - Matching with Server File
{
    QFile file(patchFile.localPath);
    if (!file.open(QIODevice::ReadOnly)) // Open Local File
        return false;

    if (file.size() != patchFile.size) // Local File - Is different with Server
        return false;

    QCryptographicHash hash(QCryptographicHash::Sha256);
    if (!hash.addData(&file))
        return false;

    return hash.result().toHex() == patchFile.sha256.toLatin1().toLower(); // Local File - Is different with Server
}

bool CPatchVerifier::IsProperFile(const TPatchFile& patchFile) // Checking just a Server File
{
    if (patchFile.path.isEmpty())
        return false;

    if (patchFile.size < 0)
        return false;

    if (patchFile.sha256.size() != 64)
        return false;

    return true;
}