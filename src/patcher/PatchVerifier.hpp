#pragma once

#include <QString>

class CPatchVerifier
{
public:
    static bool IsMatching(const QString& path, const QString& expectedSHA256, qint64 expectedSize);
};
