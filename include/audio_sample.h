#pragma once

// Each .mlp starts with a count, 36-byte sample headers and the first
// chunk of every sample. A .mls holds the remaining PCM, aligned to 512.
struct SampleFormat {
    unsigned short tag, channels;
    unsigned sampleRate, bytesPerSecond;
    unsigned short blockSize, bitsPerSample, extraBytes, formatSize;
};

struct SampleHeader {
    unsigned preloadOffset, preloadBytes, streamOffset;
    SampleFormat format;
    unsigned frames;
};

struct AudioRead {
    unsigned internal, internalHigh;
    unsigned offset, offsetHigh;
    unsigned completed;
};

typedef void (__stdcall *AudioReadCallback)(unsigned error, unsigned bytes, AudioRead *read);

struct AudioSample {
    SampleHeader *header;
    unsigned char *preload;
    int file;
    unsigned alignment;

    AudioSample(SampleHeader *info, unsigned char *data, int stream, unsigned sectorSize);
    ~AudioSample();
    SampleHeader *info();
    unsigned byteCount();
    int read(unsigned offset, unsigned char *out, unsigned size, AudioRead *request, unsigned *actual);
};

struct SampleSlot {
    unsigned reading, status;
    AudioRead request;
    unsigned size;
};

// Game-side view of the library deque and the platform stream interface.
struct SampleQueue {
    SampleQueue();
    ~SampleQueue();
    unsigned char storage[20];
    unsigned size() const;
    unsigned &operator[](unsigned index);
    void pop_front();
    void push_back(const unsigned &index);
};

struct StreamPacket {
    void *data;
    unsigned size;
    unsigned *completed, *status;
    unsigned context;
    void *timestamp;
};

struct SoundStream {
    virtual unsigned __stdcall retain() = 0;
    virtual unsigned __stdcall release() = 0;
    virtual int __stdcall getInfo(void *info) = 0;
    virtual int __stdcall getStatus(unsigned *status) = 0;
    virtual int __stdcall process(StreamPacket *in, StreamPacket *out) = 0;
    virtual int __stdcall discontinuity() = 0;
};

struct StreamDescription {
    unsigned flags, packets;
    SampleFormat *format;
    void (__stdcall *callback)(void *, unsigned, unsigned);
    void *context;
    void *routing;
};
