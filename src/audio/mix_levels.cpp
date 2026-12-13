#include "audio_api.h"
#include "music_decoder.h"

int AudioMixer::combinedEffectsLevel()
{
    return effectsLevel * masterLevel / 6400 + effectsLevel + masterLevel;
}

int AudioMixer::combinedMusicLevel()
{
    return musicLevel * masterLevel / 6400 + musicLevel + masterLevel;
}

// Second virtual entry in the mixer dispatch table at 0x40bfac.
void AudioMixer::service()
{
    update();
}

int SoundEffect::setPitch(int pitch)
{
    if (buffer)
        return setStreamPitch(buffer, pitch);
    return (int)0x80004005;
}

int SoundEffect::setMixerLevel(int value)
{
    lock();
    mixerLevel = value;
    int result = applyLevel();
    unlock();
    return result;
}

extern const float mixerSpatialScale = 2.0f;
