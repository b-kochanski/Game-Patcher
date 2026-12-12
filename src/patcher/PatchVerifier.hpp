#pragma once

#include <QString>

#include "src/patcher/PatchConstants.hpp"

class CPatchVerifier
{
public:
    static bool IsMatching(const TPatchFile& patchFile);
    static bool IsProperFile(const TPatchFile& patchFile);
};
