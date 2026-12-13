#pragma once

struct SceneFile {
    const char *path;
    unsigned size;
};

struct ArchiveEntry {
    unsigned offset, packedSize, size, unknown0c;
};

// The stream has separate arrays for flag words, literal bytes and
// (dictionary position, length) pairs. Its first two words locate the
// literal and pair arrays relative to the start of the entry.
struct ArchiveDecoder {
    unsigned char window[4096];
    const unsigned char *source;
    unsigned unknown1004, packedSize;
    int cursor, unknown1010;
    const unsigned *words;
    const unsigned short *pairs;
    const unsigned char *literals;
    unsigned char unknown1020;
    unsigned mask, flags;
    unsigned unknown102c;
};

void initDecoder(ArchiveDecoder *decoder, const unsigned char *input, unsigned size);
int decodeEntry(ArchiveDecoder *decoder, unsigned char *dest);
unsigned char *unpackEntry(const unsigned char *archive, const ArchiveEntry *entry);
