#pragma once

#include "media_archive.h"

// Embedded path in GameAudio. Keep the string implementation external.
struct AudioPath {
    unsigned char storage[28];
    AudioPath();
    AudioPath(const char *name);
    ~AudioPath();
    AudioPath &operator=(const char *name);
    AudioPath &operator=(const AudioPath &other);
    const char *c_str();
};

AudioPath operator+(const AudioPath &prefix, const char *name);
AudioPath operator+(const AudioPath &directory, const AudioPath &filename);

extern const char *trackNames[66];
extern const char *stageBankNames[69];
extern const char *sceneBankNames[3][31][7];
extern const char *playerBankNames[18];
extern const unsigned char (*stageBankIndices[3])[3];

struct TrackEntry {
    unsigned short track, plays;

    TrackEntry(unsigned short id, unsigned short count);
    bool operator==(const TrackEntry &other) const;
};

// These interfaces stand in for the library's vector, iterator and find.
struct TrackIterator {
    TrackEntry *item;
    TrackIterator(TrackEntry *entry);
    TrackEntry &operator*() const;
    bool operator!=(const TrackIterator &other) const;
};

struct TrackCache {
    TrackCache();
    ~TrackCache();
    unsigned char storage[16];
    TrackIterator begin();
    TrackIterator end();
    TrackEntry &operator[](unsigned index);
    unsigned size() const;
    TrackIterator erase(TrackIterator position);
    void push_back(const TrackEntry &entry);
};

TrackIterator findTrack(TrackIterator first, TrackIterator last, const TrackEntry &track);
