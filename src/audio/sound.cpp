#include "audio_api.h"

#ifdef _MSC_VER
void *operator new[](unsigned bytes);
void operator delete[](void *memory);
#endif

void SoundEffect::init(SoundBank *bank, AudioSample *source, AudioMixer *audio, AudioScene *world,
                       unsigned char *memory, unsigned packetSize, unsigned packets)
{
    mixer = audio;
    device = audio->device();
    owner = bank;
    buffer = 0;
    sample = source;
    scene = world;
    offset = 0;
    repeat = false;
    playFlag = false;
    endOfSample = false;
    autoRelease = false;
    fading = false;
    fadeTime = 0;
    fadeStart = 0;
    level = 0;
    mixerLevel = 0;
    fadeLevel = 0;
    startGrace = 10;
    stopGrace = 5;
    chunkSize = packetSize;
    slotCount = packets;
    data = memory;
    slots = new SampleSlot[slotCount];
    for (unsigned i = 0; i < slotCount; ++i) {
        slots[i].reading = 0;
        slots[i].status = 0;
        slots[i].size = 0;
    }
}

SoundEffect::SoundEffect(SoundBank *bank, AudioSample *sample, AudioMixer *owner,
                         AudioScene *scene, unsigned char *memory, unsigned packetSize,
                         unsigned packets)
{
    init(bank, sample, owner, scene, memory, packetSize, packets);
    stereo = false;
    spatial = false;
    createStream(16);
    setSpatial(false);
}

SoundEffect::SoundEffect(SoundBank *bank, AudioSample *sample, AudioMixer *owner,
                         unsigned char *memory, unsigned packetSize, unsigned packets)
{
    init(bank, sample, owner, 0, memory, packetSize, packets);
    stereo = true;
    spatial = false;
    createStream(0);
    setSpatial(false);
}

SoundEffect::~SoundEffect()
{
    if (slots)
        delete[] slots;
    if (buffer)
        buffer->release();
}
