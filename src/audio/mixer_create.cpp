#include "audio_api.h"

int AudioMixer::createBank(SoundBank **out)
{
    *out = new SoundBank(this);
    return 0;
}

int AudioMixer::createScene(AudioScene **out)
{
    *out = new AudioScene(this);
    return 0;
}

int AudioMixer::createEffect(SoundBank *bank, AudioSample *sample, AudioScene *scene, SoundEffect **out)
{
    lock();
    if (freeSlots.size() > 0) {
        unsigned char index = freeSlots.front();
        freeSlots.pop();
        // Each slot supplies a pair of 8 KiB packets.
        SoundEffect *effect;
        if (scene)
            effect = new SoundEffect(bank, sample, this, scene, storage + index * SlotBytes, 8192, 2);
        else
            effect = new SoundEffect(bank, sample, this, storage + index * SlotBytes, 8192, 2);
        activeEffects.insert(SoundSlot(effect, index));
        if (out)
            *out = effect;
        effect->setMixerLevel(combinedEffectsLevel());
        effect->setPitch(0);
        unlock();
        return 0;
    }
    unlock();
    return (int)0x80004005;
}

int AudioMixer::openStream(const char *path, MusicStream **out)
{
    lock();
    MusicStream *music = new MusicStream(this);
    int code = music->open(path);
    if (code < 0) {
        delete music;
        unlock();
        return code;
    }
    activeMusic.push_back(music);
    if (out)
        *out = music;
    music->setMixerLevel(combinedMusicLevel());
    music->setPitch(0);
    unlock();
    return 0;
}
