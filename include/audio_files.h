#pragma once

#include "media_archive.h"

// Embedded path in GameAudio. Keep the string implementation external.
struct AudioPath {
    unsigned char storage[28];
    const char *c_str();
};

extern const char *trackNames[66];
extern const char *stageBankNames[69];
extern const char *sceneBankNames[3][31][7];
extern const char *playerBankNames[18];
extern const unsigned char (*stageBankIndices[3])[3];
