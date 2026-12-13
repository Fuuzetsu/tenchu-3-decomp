#include "audio_api.h"

extern "C" {
void *memset(void *data, int value, unsigned bytes);
unsigned __stdcall SleepEx(unsigned milliseconds, int alertable);
int __stdcall createSoundStream(void *device, StreamDescription *desc, SoundStream **stream,
                                void *outer);
int __stdcall pauseSoundStream(SoundStream *stream, unsigned mode);
int __stdcall flushSoundStream(SoundStream *stream, long long time, unsigned flags);
int __stdcall stopSoundStream(SoundStream *stream, long long time, unsigned flags);
}

unsigned sessionMilliseconds();

const int AudioError = (int)0x80004005;
const unsigned StreamPlaying = 0x10000;
const unsigned PacketPending = 0x8000000a;

void SoundEffect::stop()
{
    mixer->lock();
    lock();
    requestStop();
    mixer->retireEffect(this);
    unlock();
    mixer->unlock();
}

bool SoundEffect::canRelease()
{
    lock();
    if (buffer) {
        if (startGrace > 0)
            goto busy;
        if (stopGrace > 0)
            goto busy;
        if (ready.size() > 0)
            goto busy;
        unsigned status;
        if (buffer->getStatus(&status) >= 0 && !playFlag && !(status & StreamPlaying))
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

int SoundEffect::createStream(unsigned flags)
{
    StreamDescription desc;
    memset(&desc, 0, sizeof(desc));
    desc.flags = flags;
    desc.packets = slotCount;
    desc.format = &sample->info()->format;
    desc.callback = soundCallback;
    desc.context = this;
    return createSoundStream(mixer->device(), &desc, &buffer, 0);
}

int SoundEffect::findAvailable(unsigned *index)
{
    for (unsigned i = 0; i < slotCount; ++i) {
        if (!slots[i].reading && slots[i].status != PacketPending) {
            if (index)
                *index = i;
            return 1;
        }
    }
    return 0;
}

int SoundEffect::queueRead(unsigned index)
{
    unsigned actual;
    if (sample->read(offset, data + chunkSize * index, chunkSize,
                     &slots[index].request, &actual) < 0)
        return AudioError;

    unsigned slot = index;
    ready.push_back(slot);
    slots[index].reading = 1;
    slots[index].size = sample->byteCount() - offset < actual ? sample->byteCount() - offset : actual;
    offset += actual;
    if (offset >= sample->byteCount()) {
        if (repeat) {
            offset = 0;
            return 0;
        }
        endOfSample = true;
    }
    return 0;
}

int SoundEffect::sendPacket(unsigned index, bool last)
{
    slots[index].size = slots[index].size < slots[index].request.completed
                      ? slots[index].size : slots[index].request.completed;
    StreamPacket packet = {0};
    packet.data = data + chunkSize * index;
    packet.size = slots[index].size;
    packet.status = &slots[index].status;
    packet.context = last;
    int result = buffer->process(&packet, 0);
    if (result < 0)
        return result;
    if (last)
        buffer->discontinuity();
    return 0;
}

int SoundEffect::play(bool loop, bool automatic)
{
    if (!buffer)
        return AudioError;
    lock();
    repeat = loop;
    playFlag = true;
    autoRelease = automatic;
    stopGrace = 5;
    pauseSoundStream(buffer, 0);
    unlock();
    return 0;
}

int SoundEffect::update()
{
    if (!buffer)
        return AudioError;
    lock();
    if (fading) {
        int elapsed = sessionMilliseconds() - fadeStart;
        if (elapsed >= fadeTime) {
            fading = false;
            if (playFlag) {
                playFlag = false;
                repeat = false;
                // Retail exits on either device error without releasing this lock.
                int error = flushSoundStream(buffer, 0, 1);
                if (error < 0)
                    return error;
                error = stopSoundStream(buffer, 0, 1);
                if (error < 0)
                    return error;
            }
        } else {
            int progress = elapsed * 6400 / fadeTime;
            setFadeLevel(-progress);
        }
    }

    unsigned available;
    int code;
    while (findAvailable(&available)) {
        if (!playFlag || endOfSample == true)
            break;
        code = queueRead(available);
        if (code < 0)
            requestStop();
    }

    // Give completed reads a chance to run before draining in request order.
    SleepEx(0, 1);
    while (ready.size() > 0) {
        unsigned index = ready[0];
        if (slots[index].request.completed) {
            slots[index].reading = 0;
            ready.pop_front();
            if (playFlag) {
                code = sendPacket(index, endOfSample && ready.size() == 0);
                if (code < 0) {
                    requestStop();
                    break;
                }
            }
        } else {
            break;
        }
    }

    if (startGrace > 0)
        --startGrace;
    unsigned flags;
    if (buffer->getStatus(&flags) >= 0 && !playFlag && !(flags & StreamPlaying)) {
        if (stopGrace > 0)
            --stopGrace;
    }
    unlock();
    return 0;
}
