#include "audio_api.h"

#ifdef _MSC_VER
void *operator new[](unsigned bytes);
void operator delete[](void *memory);
#endif

extern "C" {
int __stdcall createAudioDevice(void *id, void **device, void *outer);
void __stdcall enableSpatialAudio();
int __stdcall setSpatialScale(void *device, float scale, unsigned apply);
int __stdcall downloadEffectsImage(const char *path, const unsigned *indices, unsigned flags, void **image);
unsigned __stdcall releaseAudioDevice(void *device);
}

extern const float mixerSpatialScale;

AudioMixer::AudioMixer(const char *effectsPath)
    : AudioService(30), unknown34(false), failed(false), pendingChanges(false),
      masterLevel(0), effectsLevel(0), musicLevel(0), unknown44(0), effectsImage(0), storage(0)
{
    if (createAudioDevice(0, &soundDevice, 0) < 0) {
        failed = true;
        return;
    }
    enableSpatialAudio();
    setSpatialScale(soundDevice, mixerSpatialScale, 0);

    unsigned indices[2];
    indices[0] = 3;
    indices[1] = 4;
    if (downloadEffectsImage(effectsPath, indices, 0, &effectsImage) < 0) {
        failed = true;
        return;
    }
    storage = new unsigned char[EffectCount * SlotBytes];
    for (int slot = 0; slot < EffectCount; ++slot)
        freeSlots.push((unsigned char)slot);
    setPriority(1);
}

AudioMixer::~AudioMixer()
{
    if (storage)
        delete[] storage;
    for (EffectIterator active = activeEffects.begin(); active != activeEffects.end(); ++active)
        delete active->effect;
    for (EffectIterator oldEffect = retiringEffects.begin(); oldEffect != retiringEffects.end(); ++oldEffect)
        delete oldEffect->effect;
    for (MusicIterator activeMusicIt = activeMusic.begin(); activeMusicIt != activeMusic.end(); ++activeMusicIt)
        delete *activeMusicIt;
    for (MusicIterator oldTrack = retiringMusic.begin(); oldTrack != retiringMusic.end(); ++oldTrack)
        delete *oldTrack;
    if (soundDevice) {
        releaseAudioDevice(soundDevice);
        soundDevice = 0;
    }
}
