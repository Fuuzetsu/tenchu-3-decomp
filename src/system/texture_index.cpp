#include "media_archive.h"
#include "file_queue.h"

extern "C" char *strcpy(char *dest, const char *source);
extern "C" char *strtok(char *text, const char *delimiters);
extern "C" unsigned strlen(const char *text);
extern "C" int _stricmp(const char *left, const char *right);

void TextureIndex::describe(int index, unsigned *size, unsigned *offset, char *name)
{
    *size = sizes[first + index];
    *offset = offsets[first + index] - offsets[first];
    basename(first + index, name);
}

void TextureIndex::basename(int index, char *name)
{
    strcpy(name, names[index]);
    char *part = strtok(name, "\\");
    do {
        strcpy(name, part);
        part = strtok(0, "\\");
    } while (part);
}

#define FIND_GROUP(start)                                               \
    int length, i;                                                      \
    char *leaf;                                                         \
    char name[44], groupPath[128];                                      \
    strcpy(groupPath, path);                                            \
    leaf = strtok(groupPath, "\\");                                     \
    do {                                                                \
        strcpy(groupPath, leaf);                                        \
        leaf = strtok(0, "\\");                                         \
    } while (leaf);                                                     \
    length = strlen(groupPath);                                         \
    for (i = (start); i < count; ++i) {                                 \
        strcpy(name, names[i]);                                         \
        name[length] = 0;                                               \
        if (!_stricmp(groupPath, name)) {                                 \
            next = i + 1;                                               \
            return i;                                                   \
        }                                                               \
    }                                                                   \
    next = -1;                                                          \
    return -1

int TextureIndex::findFirst(const char *path)
{
    FIND_GROUP(0);
}

int TextureIndex::findNext(const char *path)
{
    if (next == -1)
        return -1;
    FIND_GROUP(next);
}

void TextureIndex::begin(const char *groupPath, void **buffer, unsigned size)
{
    int index = findFirst(groupPath);
    first = index;
    consumed = 0;
    remaining = 0;
    phase = 0;
    if (!size) {
        while (index != -1) {
            ++remaining;
            size += sizes[index];
            index = findNext(groupPath);
        }
    } else {
        while (index != -1) {
            ++remaining;
            index = findNext(groupPath);
        }
    }
    target = buffer;
    pool->allocate(target, size);
}

// Each texture in a batch has its own length mask. No padding is inserted
// between textures beyond the sector rounding already included in sizes.
#define DECODE_BATCH()                                                  \
    unsigned *p = (unsigned *)*target;                                  \
    int word, n;                                                        \
    for (n = 0; n < batchCount; ++n) {                                  \
        for (word = 0; word < (int)sizes[first + n] / 4; ++word) {      \
            *p = ~sizes[first + n] ^ *p;                                \
            ++p;                                                        \
        }                                                               \
    }                                                                   \
    phase = 0;                                                          \
    return batchCount

int TextureIndex::poll(const char *group, void **buffer, unsigned limit)
{
    switch (phase) {
    case 0:
        if (consumed >= remaining)
            return 0;
        first += consumed;
        remaining -= consumed;
        consumed = 0;
        batchCount = 0;
        batchSize = 0;
        for (int i = 0; i < remaining; ++i) {
            if (batchSize + sizes[first + i] > limit)
                break;
            batchSize += sizes[first + i];
            ++batchCount;
            ++consumed;
        }
        ++phase;
        break;
    case 1:
        if (limit == (unsigned)-1) {
            fileQueue.transfer(ReadExisting, filename, target, batchSize, offsets[first]);
            DECODE_BATCH();
        }
        requestIndex = fileQueue.enqueue(ReadExisting, filename, target, batchSize, offsets[first]);
        ++phase;
        break;
    case 2:
        if (fileQueue.poll(requestIndex) > 0) {
            DECODE_BATCH();
        }
    }
    return -1;
}
