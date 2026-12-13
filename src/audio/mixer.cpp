#include "audio_api.h"

extern "C" int __stdcall commitAudioChanges(void *device);
extern "C" void __stdcall serviceAudioDevice();

const int AudioError = (int)0x80004005;

void AudioMixer::update()
{
    lock();
    if (pendingChanges) {
        commitAudioChanges(soundDevice);
        pendingChanges = false;
    }
    serviceAudioDevice();
    {
        EffectIterator it = activeEffects.begin();
        while (it != activeEffects.end()) {
            if (it->effect->autoRelease && it->effect->canRelease()) {
                EffectIterator old = it;
                ++it;
                delete old->effect;
                freeSlots.push(old->slot);
                activeEffects.erase(old);
                continue;
            }
            it->effect->update();
            ++it;
        }
    }
    for (MusicIterator track = activeMusic.begin(); track != activeMusic.end(); ++track)
        (*track)->update();
    {
        EffectIterator it = retiringEffects.begin();
        while (it != retiringEffects.end()) {
            if (it->effect->canRelease()) {
                EffectIterator old = it;
                ++it;
                delete old->effect;
                freeSlots.push(old->slot);
                retiringEffects.erase(old);
                continue;
            }
            it->effect->update();
            ++it;
        }
    }
    // The game advances the iterator after erase instead of taking its return value.
    for (MusicIterator oldTrack = retiringMusic.begin(); oldTrack != retiringMusic.end(); ++oldTrack) {
        if ((*oldTrack)->canRelease()) {
            delete *oldTrack;
            retiringMusic.erase(oldTrack);
        } else {
            (*oldTrack)->update();
        }
    }
    if (pendingChanges) {
        pendingChanges = false;
        commitAudioChanges(soundDevice);
    }
    unlock();
}

int AudioMixer::retireEffect(SoundEffect *sound)
{
    lock();
    EffectIterator it = activeEffects.find(sound);
    if (it == activeEffects.end()) {
        unlock();
        return AudioError;
    }
    it->effect->requestStop();
    retiringEffects.insert(*it);
    activeEffects.erase(it);
    unlock();
    return 0;
}

void AudioMixer::clearEffects()
{
    lock();
    while (activeEffects.size())
        activeEffects.begin()->effect->stop();
    unlock();
}

int AudioMixer::stopBank(SoundBank *bank)
{
    lock();
    EffectIterator it = activeEffects.begin();
    while (it != activeEffects.end()) {
        if (it->effect->bank() == bank) {
            EffectIterator old = it;
            ++it;
            old->effect->stop();
            continue;
        }
        ++it;
    }
    unlock();
    return 0;
}

int AudioMixer::retireStream(MusicStream *stream)
{
    lock();
    MusicIterator it = findStream(activeMusic.begin(), activeMusic.end(), stream);
    if (it == activeMusic.end()) {
        unlock();
        return AudioError;
    }
    (*it)->stop();
    retiringMusic.push_back(*it);
    activeMusic.erase(it);
    unlock();
    return 0;
}

int AudioMixer::setEffectsLevel(int level)
{
    lock();
    effectsLevel = level;
    int volume = combinedEffectsLevel();
    for (EffectIterator it = activeEffects.begin(); it != activeEffects.end(); ++it) {
        int result = it->effect->setMixerLevel(volume);
        if (result < 0) {
            unlock();
            return result;
        }
    }
    unlock();
    return 0;
}

int AudioMixer::setMusicLevel(int level)
{
    lock();
    musicLevel = level;
    int volume = combinedMusicLevel();
    for (MusicIterator it = activeMusic.begin(); it != activeMusic.end(); ++it) {
        int result = (*it)->setMixerLevel(volume);
        if (result < 0) {
            unlock();
            return result;
        }
    }
    unlock();
    return 0;
}

bool AudioMixer::usesBank(SoundBank *bank)
{
    lock();
    for (EffectIterator it = activeEffects.begin(); it != activeEffects.end(); ++it) {
        if (it->effect->bank() == bank) {
            unlock();
            return true;
        }
    }
    for (EffectIterator it = retiringEffects.begin(); it != retiringEffects.end(); ++it) {
        if (it->effect->bank() == bank) {
            unlock();
            return true;
        }
    }
    unlock();
    return false;
}
