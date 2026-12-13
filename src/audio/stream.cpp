#include "audio_api.h"
#include "music_decoder.h"

extern "C" void *memset(void *out, int value, unsigned bytes);
float log10(float value);
int clampLevel(const int &low, const int &value, const int &high);

const int StreamError = (int)0x80004005;
const unsigned PacketPending = 0x8000000a;
const unsigned StreamPlaying = 0x10000;
const unsigned DecoderReady = 2;

void __stdcall musicCallback(void *context, unsigned last, unsigned status)
{
    MusicStream *stream = (MusicStream *)context;
    if (status == 0 && last == 1) {
        stream->lock();
        stream->stop();
        stream->stopFlag = true;
        stream->unlock();
    }
}

MusicStream::MusicStream(AudioMixer *owner)
    : mixer(owner), decoder(0), output(0), decoderStatus(0), repeat(false), playing(false),
      paused(false), endOfFile(false), stopFlag(false), endFlag(false), level(0), mixerLevel(0)
{
    for (int i = 0; i < PacketCount; ++i)
        status[i] = 0;
}

MusicStream::~MusicStream()
{
    if (decoder)
        decoder->release();
    if (output)
        output->release();
}

void MusicStream::release()
{
    mixer->lock();
    lock();
    playing = false;
    repeat = false;
    if (output) {
        flushSoundStream(output, 0, 1);
        stopSoundStream(output, 0, 1);
    }
    mixer->retireStream(this);
    unlock();
    mixer->unlock();
}

bool MusicStream::canRelease()
{
    lock();
    if (endFlag)
        goto complete;
    if (output) {
        unsigned flags;
        for (int i = 0; i < PacketCount; ++i) {
            if (status[i] == PacketPending)
                goto busy;
        }
        if (output->getStatus(&flags) >= 0 && !(flags & StreamPlaying))
            goto complete;
        goto busy;
    }
complete:
    unlock();
    return true;
busy:
    unlock();
    return false;
}

int MusicStream::open(const char *path)
{
    lock();
    endFlag = false;
    MusicSource options = {0};
    options.path = path;
    options.flags = 0;
    options.bufferSize = 65536;
    int code = createMusicDecoder(&options, &decoder);
    if (code < 0) {
        endFlag = true;
        unlock();
        return code;
    }
    decoderStatus = 0;
    unlock();
    return 0;
}

int MusicStream::createOutput()
{
    MusicDetails details;
    int error = decoder->details(&details);
    if (error < 0)
        return error;

    SampleFormat sampleFormat;
    makePcmFormat(details.channels, details.rate, 16, &sampleFormat);
    StreamDescription description;
    memset(&description, 0, sizeof(description));
    description.packets = PacketCount;
    description.format = &sampleFormat;
    description.callback = musicCallback;
    description.context = this;
    error = createMusicOutput(&description, &output);
    if (error < 0)
        return error;
    applyLevel();
    setStreamPitch(output, pitch);
    if (!playing)
        pauseSoundStream(output, 1);
    return 0;
}

int MusicStream::findAvailable(unsigned *index)
{
    for (unsigned i = 0; i < PacketCount; ++i) {
        if (status[i] != PacketPending) {
            if (index)
                *index = i;
            return 1;
        }
    }
    return 0;
}

int MusicStream::decode(unsigned index)
{
    unsigned read;
    unsigned loaded = 0;
    StreamPacket destination = {0};
    destination.data = packets[index];
    destination.size = PacketSize;
    destination.completed = &read;
    destination.status = &status[index];
    while (loaded < PacketSize) {
        int hr = decoder->process(0, &destination);
        if (hr < 0)
            return hr;
        loaded += read;
        if (read < destination.size) {
            destination.data = (unsigned char *)destination.data + read;
            destination.size -= read;
            if (repeat) {
                hr = decoder->rewind();
                if (hr < 0)
                    return hr;
            } else {
                endOfFile = true;
                break;
            }
        }
    }
    return 0;
}

int MusicStream::submit(unsigned index)
{
    // A short final decode still submits a full packet.
    StreamPacket packet = {0};
    packet.data = packets[index];
    packet.size = PacketSize;
    packet.status = &status[index];
    packet.context = endOfFile;
    int result = output->process(&packet, 0);
    if (result < 0)
        return result;
    if (endOfFile) {
        if (decoder)
            decoder->discontinuity();
        output->discontinuity();
    }
    return 0;
}

int MusicStream::update()
{
    if (!decoder)
        return StreamError;
    lock();
    decoder->service();
    int code;
    if (!(decoderStatus & DecoderReady)) {
        code = decoder->getStatus(&decoderStatus);
        if (code < 0) {
            unlock();
            return code;
        }
        if (!(decoderStatus & DecoderReady)) {
            unlock();
            return 0;
        }
        if (createOutput() < 0) {
            unlock();
            return StreamError;
        }
    }
    unsigned freePacket;
    while (findAvailable(&freePacket)) {
        if (!playing || endOfFile == true)
            break;
        code = decode(freePacket);
        if (code < 0) {
            unlock();
            return code;
        }
        code = submit(freePacket);
        if (code < 0) {
            unlock();
            return code;
        }
    }
    unlock();
    return 0;
}

int MusicStream::play(bool loop)
{
    lock();
    int result = decoder->getStatus(&decoderStatus);
    if (result < 0) {
        unlock();
        return result;
    }
    repeat = loop;
    playing = true;
    paused = false;
    endOfFile = false;
    stopFlag = false;
    if (!(decoderStatus & DecoderReady)) {
        unlock();
        return 0;
    }
    pauseSoundStream(output, 0);
    unlock();
    return 0;
}

int MusicStream::stop()
{
    lock();
    if (playing) {
        playing = false;
        paused = false;
        repeat = false;
        if (decoder)
            decoder->rewind();
        if (output) {
            flushSoundStream(output, 0, 1);
            stopSoundStream(output, 0, 1);
        }
    }
    unlock();
    return 0;
}

int MusicStream::resume()
{
    if (!output)
        return StreamError;
    lock();
    int result;
    if (paused) {
        playing = true;
        paused = false;
        result = pauseSoundStream(output, 0);
    } else {
        result = StreamError;
    }
    unlock();
    return result;
}

int MusicStream::pause()
{
    if (!output)
        return StreamError;
    lock();
    int result;
    if (!paused) {
        playing = false;
        paused = true;
        result = pauseSoundStream(output, 1);
    } else {
        result = StreamError;
    }
    unlock();
    return result;
}

int MusicStream::setPitch(int value)
{
    pitch = value;
    if (output)
        return setStreamPitch(output, value);
    return StreamError;
}

int MusicStream::setMixerLevel(int value)
{
    mixerLevel = value;
    return applyLevel();
}

int MusicStream::applyLevel()
{
    if (!output)
        return StreamError;
    if (level > 0)
        level = 0;
    if (level < -6400)
        level = -6400;
    if (mixerLevel > 0)
        mixerLevel = 0;
    if (mixerLevel < -6400)
        mixerLevel = -6400;
    float gain = (level + 6400) / 6400.0f;
    float masterGain = (mixerLevel + 6400) / 6400.0f;
    gain *= masterGain;
    int db;
    if (gain != 0.0f)
        db = clampLevel(-10000, (int)(log10(gain) * 2000.0f), 0);
    else
        db = -6400;
    return setBufferVolume(output, db);
}
