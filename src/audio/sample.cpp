#include "audio_sample.h"

extern "C" void *memcpy(void *out, const void *data, unsigned bytes);
extern "C" int __stdcall ReadFileEx(int file, void *out, unsigned size, AudioRead *request,
                                    AudioReadCallback completion);

AudioSample::AudioSample(SampleHeader *info, unsigned char *data, int stream, unsigned sectorSize)
{
    header = info;
    preload = data;
    file = stream;
    alignment = sectorSize;
}

SampleHeader *AudioSample::info()
{
    return header;
}

unsigned AudioSample::byteCount()
{
    return header->frames * header->format.channels * (header->format.bitsPerSample / 8);
}

void __stdcall sampleReadComplete(unsigned error, unsigned bytes, AudioRead *request)
{
    request->completed = bytes;
}

int AudioSample::read(unsigned offset, unsigned char *out, unsigned size, AudioRead *request,
                      unsigned *actual)
{
    unsigned loaded = 0;
    if (offset % alignment)
        return (int)0x80004005;

    // Playback clamps the submitted size later. This calculation is unused.
    unsigned decodedSize = header->frames * header->format.channels
                         * (header->format.bitsPerSample / 8);
    if (offset < header->preloadBytes) {
        int copyBytes = header->preloadBytes - offset < size ? header->preloadBytes - offset : size;
        if (copyBytes > 0) {
            memcpy(out, preload + offset, copyBytes);
            size -= copyBytes;
            offset += copyBytes;
            loaded += copyBytes;
            out += copyBytes;
            request->completed = copyBytes;
        }
        // Even a short copy finishes the request. Streaming starts on a later call.
        if (actual)
            *actual = loaded;
        return 0;
    }

    int chunk = size;
    if (chunk > 0) {
        request->offset = header->streamOffset + offset - header->preloadBytes;
        request->offsetHigh = 0;
        request->completed = 0;
        if (!ReadFileEx(file, out, chunk, request, sampleReadComplete))
            return (int)0x80004005;
        loaded = chunk;
    }
    if (actual)
        *actual = loaded;
    return 0;
}

AudioSample::~AudioSample()
{
}
