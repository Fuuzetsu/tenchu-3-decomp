#pragma once

class BlockPool;

struct MediaDirectory {
    char filename[128];
    void *header;
    int count;
    unsigned *sizes, *offsets;
    char (*names)[44];
    unsigned *dimensions;
    BlockPool *pool;
    void **target;
    int requestIndex;
    int first;

    void close();
    const char *path();
    int find(const char *name);
    unsigned size(int index);
    unsigned offset(int index);
    void getDimensions(const char *name, unsigned *width, unsigned *height);
};

struct ArchiveIndex : MediaDirectory {
    ArchiveIndex();
    ~ArchiveIndex();
    int pollRead(const char *name, void **output);
    int loadIndex(const char *path, BlockPool *memory);
};

struct MediaArchive : ArchiveIndex {
    void *retained, *buffer;
    int request;
    unsigned transferred;
    int step;
    unsigned total, processed, chunkSize, sourceOffset, outputOffset;

    MediaArchive();
    ~MediaArchive();
    int open(const char *path);
    void *readNow(const char *name, unsigned *size);
    void *readNow(const char *name, unsigned *size, int keep);
    void *readEntry(const char *name, unsigned *size);
    void *pollEntry(const char *name, unsigned *size, int keep);
    int extractFile(const char *name, const char *destination, unsigned offset);
};

struct TextureIndex : MediaDirectory {
    int consumed, remaining, next;
    int phase, batchCount;
    unsigned batchSize;

    TextureIndex();
    ~TextureIndex();
    int loadIndex(const char *path, BlockPool *memory);
    void begin(const char *group, void **buffer, unsigned size);
    int poll(const char *group, void **buffer, unsigned limit);
    void describe(int index, unsigned *size, unsigned *offset, char *name);
    void basename(int index, char *name);
    int findFirst(const char *path);
    int findNext(const char *path);
};
