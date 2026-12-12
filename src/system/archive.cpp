#include "archive.h"
#include "block_pool.h"
#include "resource.h"

enum { WindowMask = 4095 };
const unsigned FirstFlag = 0x80000000;

int decodeEntry(ArchiveDecoder *decoder, unsigned char *dest)
{
    struct {
        int cursor;
        const unsigned *header;
        short pad1;
        unsigned char pad2;
        unsigned char value;
        unsigned flags;
        const unsigned short *pairs;
        int last;
        unsigned char *out;
        unsigned short pair;
        unsigned mask;
        int literal;
        int i;
        const unsigned *words;
        int from;
        const unsigned char *literals;
    } stream;

    stream.out = dest;
    stream.header = (const unsigned *)decoder->source;
    stream.i = *stream.header++;
    stream.literals = decoder->source + stream.i;
    stream.i = *stream.header;
    stream.pairs = (const unsigned short *)(decoder->source + stream.i);
    stream.words = (const unsigned *)(decoder->source + 8);
    stream.mask = FirstFlag;
    stream.flags = 0;
    stream.cursor = 1;
    for (;;) {
        if (stream.mask == FirstFlag)
            stream.flags = *stream.words++;
        if (stream.flags & stream.mask)
            stream.literal = 1;
        else
            stream.literal = 0;
        stream.mask >>= 1;
        if (!stream.mask)
            stream.mask = FirstFlag;

        if (stream.literal) {
            stream.value = *stream.literals++;
            *stream.out++ = stream.value;
            decoder->window[stream.cursor] = stream.value;
            stream.cursor = (stream.cursor + 1) & WindowMask;
        } else {
            stream.pair = *stream.pairs++;
            stream.last = stream.pair & 15;
            stream.from = stream.pair >> 4;
            if (!stream.from)
                break;
            // The low nibble encodes a run of 2 to 17 bytes, inclusive.
            ++stream.last;
            for (stream.i = 0; stream.i <= stream.last; ++stream.i) {
                stream.value = decoder->window[(stream.from + stream.i) & WindowMask];
                *stream.out++ = stream.value;
                decoder->window[stream.cursor] = stream.value;
                stream.cursor = (stream.cursor + 1) & WindowMask;
            }
        }
    }
    return 1;
}

void initDecoder(ArchiveDecoder *decoder, const unsigned char *input, unsigned size)
{
    const unsigned char *literals;
    unsigned i;
    const unsigned *words;
    const unsigned short *pairs;
    const unsigned *header;
    decoder->window[0] = 0;
    decoder->source = input;
    decoder->unknown1004 = 0;
    decoder->packedSize = size;
    decoder->cursor = 1;
    decoder->unknown1020 = 0;
    decoder->mask = FirstFlag;
    decoder->flags = 0;
    header = (const unsigned *)input;
    i = *header++;
    literals = decoder->source + i;
    i = *header;
    pairs = (const unsigned short *)(decoder->source + i);
    words = (const unsigned *)(decoder->source + 8);
    decoder->words = words;
    decoder->pairs = pairs;
    decoder->literals = literals;
}

unsigned char *unpackEntry(const unsigned char *archive, const ArchiveEntry *entry)
{
    ArchiveDecoder decoder;
    unsigned char *data;
    initDecoder(&decoder, archive + entry->offset, entry->packedSize);
    resourcePool.allocate((void **)&data, entry->size);
    prepareResource(0);
    decodeEntry(&decoder, data);
    return data;
}
