#include "audio_api.h"
#include "music_decoder.h"
#include <cassert>
#include <cstring>
#include <vector>

static int pitch, pauseMode, openError;
static void (*completion)(void *, unsigned, unsigned);
static void *owner;

struct TestDecoder : MusicDecoder {
    unsigned ready, rewinds, services, endings, releases;
    unsigned remaining, length;

    unsigned retain() { return 1; }
    unsigned release() { return ++releases; }
    int getInfo(void *) { return 0; }
    int getStatus(unsigned *out) { *out = ready; return 0; }
    int discontinuity() { ++endings; return 0; }
    void service() { ++services; }
    void reserved1c() {}
    void reserved20() {}
    int rewind()
    {
        ++rewinds;
        remaining = length;
        return 0;
    }
    int process(StreamPacket *in, StreamPacket *packet)
    {
        assert(!in && packet->completed && packet->status);
        unsigned n = remaining < packet->size ? remaining : packet->size;
        memset(packet->data, 1 + rewinds, n);
        *packet->completed = n;
        remaining -= n;
        return 0;
    }
    int details(MusicDetails *out)
    {
        out->rate = 48000;
        out->channels = 2;
        return 0;
    }
};

struct TestOutput : SoundStream {
    unsigned releases, endings, state;
    std::vector<StreamPacket> packets;
    unsigned retain() { return 1; }
    unsigned release() { return ++releases; }
    int getInfo(void *) { return 0; }
    int getStatus(unsigned *out) { *out = state; return 0; }
    int discontinuity() { ++endings; return 0; }
    int process(StreamPacket *packet, StreamPacket *out)
    {
        assert(!out && packet->status && packet->size == 8192);
        *packet->status = 0x8000000a;
        packets.push_back(*packet);
        return 0;
    }
};

static TestDecoder decoder;
static TestOutput output;

extern "C" int createMusicDecoder(const MusicSource *source, MusicDecoder **out)
{
    assert(!strcmp(source->path, "song.wma") && source->bufferSize == 65536);
    if (!openError)
        *out = &decoder;
    return openError;
}

extern "C" void makePcmFormat(unsigned short channels, unsigned rate, unsigned short bits,
                               SampleFormat *format)
{
    assert(rate == 48000 && channels == 2 && bits == 16);
    format->sampleRate = rate;
}

extern "C" int createMusicOutput(StreamDescription *description, SoundStream **out)
{
    assert(description->packets == 8 && description->format->sampleRate == 48000);
    completion = description->callback;
    owner = description->context;
    *out = &output;
    return 0;
}

extern "C" int setStreamPitch(SoundStream *, int value)
{
    pitch = value;
    return 0;
}

int testMusicPause(SoundStream *stream, unsigned mode)
{
    assert(stream == &output);
    pauseMode = mode;
    return 0;
}

void checkMusicStream()
{
    AudioMixer mixer = {};
    mixer.masterLevel = -3200;
    mixer.effectsLevel = -1600;
    mixer.musicLevel = -6400;
    assert(mixer.combinedEffectsLevel() == -4000 && mixer.combinedMusicLevel() == -6400);

    openError = -17;
    {
        MusicStream stream(&mixer);
        assert(stream.open("song.wma") == openError && stream.finished() && stream.canRelease());
    }
    openError = 0;
    {
        MusicStream stream(&mixer);
        memset(stream.packets, 0x55, sizeof(stream.packets));
        decoder.remaining = decoder.length = 9000;
        assert(!stream.open("song.wma") && !stream.finished());
        assert(stream.setPitch(87) < 0 && stream.pause() < 0);
        assert(!stream.play(false) && stream.playing);
        assert(!stream.update() && decoder.services == 1 && !stream.output);
        decoder.ready = 2;
        assert(!stream.update() && pitch == 87 && stream.output == &output);
        assert(stream.endOfFile && output.packets.size() == 2 && !stream.canRelease());
        assert(!output.packets[0].context && output.packets[1].context == 1);
        assert(output.endings == 1 && decoder.endings == 1);
        assert(stream.packets[1][807] == 1 && stream.packets[1][808] == 0x55);
        assert(!stream.pause() && pauseMode == 1 && stream.pause() < 0);
        assert(!stream.resume() && !pauseMode && stream.resume() < 0);
        completion(owner, 1, 0);
        assert(!stream.playing && stream.stopped() && decoder.rewinds == 1);
        for (auto &packet : output.packets)
            *packet.status = 0;
        output.state = 0x10000;
        assert(!stream.canRelease());
        output.state = 0;
        assert(stream.canRelease());

        output.packets.clear();
        assert(!stream.play(true) && !stream.stopped());
        assert(!stream.update() && output.packets.size() == 8 && !stream.findAvailable(0));
        assert(!stream.endOfFile && stream.packets[1][807] == 2 && stream.packets[1][808] == 3);
        stream.status[3] = 0;
        assert(!stream.update() && output.packets.size() == 9);
        assert(output.packets.back().data == stream.packets[3] && !output.packets.back().context);
        stream.release();
        assert(!stream.playing && !stream.repeat);
    }
    assert(output.releases == 1 && decoder.releases == 1);
}
