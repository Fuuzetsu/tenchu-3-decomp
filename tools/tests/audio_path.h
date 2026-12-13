#pragma once

#include "audio_files.h"
#include <cassert>
#include <cstring>
#include <string>

// Test strings fit in the inline storage of this stand-in.
AudioPath::AudioPath() { storage[0] = 0; }
AudioPath::AudioPath(const char *text) { *this = text; }
AudioPath::~AudioPath() {}
const char *AudioPath::c_str() { return (const char *)storage; }
AudioPath &AudioPath::operator=(const char *text)
{
    assert(strlen(text) < sizeof(storage));
    strcpy((char *)storage, text);
    return *this;
}
AudioPath &AudioPath::operator=(const AudioPath &other)
{
    return *this = (const char *)other.storage;
}
AudioPath operator+(const AudioPath &prefix, const char *text)
{
    return AudioPath((std::string((const char *)prefix.storage) + text).c_str());
}

AudioPath operator+(const AudioPath &directory, const AudioPath &filename)
{
    return directory + (const char *)filename.storage;
}
