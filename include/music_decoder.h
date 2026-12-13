#pragma once

#include "audio_sample.h"

struct MusicSource {
    const char *path;
    unsigned reserved, flags, bufferSize;
};

struct MusicDetails {
    unsigned unknown00, rate;
    unsigned short channels;
    unsigned char remainder[10];
};

// The game owns the PCM packet ring. The decoder and sound stream are
// platform objects. Unused virtual entries preserve their call offsets.
struct MusicDecoder : SoundStream {
    virtual int __stdcall rewind() = 0;
    virtual void __stdcall reserved1c() = 0;
    virtual void __stdcall reserved20() = 0;
    virtual void __stdcall service() = 0;
    virtual int __stdcall details(MusicDetails *out) = 0;
};

extern "C" {
int __stdcall createMusicDecoder(const MusicSource *source, MusicDecoder **decoder);
void __stdcall makePcmFormat(unsigned short channels, unsigned rate, unsigned short bits,
                             SampleFormat *format);
int __stdcall createMusicOutput(StreamDescription *description, SoundStream **out);
int __stdcall setStreamPitch(SoundStream *stream, int pitch);
int __stdcall setBufferVolume(void *stream, int volume);
int __stdcall pauseSoundStream(SoundStream *stream, unsigned mode);
int __stdcall flushSoundStream(SoundStream *stream, long long time, unsigned flags);
int __stdcall stopSoundStream(SoundStream *stream, long long time, unsigned flags);
}
