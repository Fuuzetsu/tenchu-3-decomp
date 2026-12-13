#include "audio.h"
#include "audio_api.h"
#include "save.h"

int channelAttenuation(unsigned short value)
{
    if (value > MaxVolume)
        value = MaxVolume;
    return value * 6400 / MaxVolume - 6400;
}

int effectsAttenuation(unsigned short value)
{
    if (value > MaxVolume)
        value = MaxVolume;
    return value * 5400 / MaxVolume - 6400;
}

bool GameAudio::setEffectsVolume(unsigned short volume)
{
    effectsLevel = effectsAttenuation(volume);
    bool success = mixer->setEffectsLevel(effectsLevel) >= 0;
    return success;
}

bool GameAudio::setMusicVolume(unsigned short volume)
{
    musicLevel = channelAttenuation(volume);
    bool success = mixer->setMusicLevel(musicLevel) >= 0;
    return success;
}

int setMusicVolume(unsigned short left, unsigned short right)
{
    return gameAudio->setMusicVolume(left);
}

unsigned short volumeSetting(signed char percent)
{
    unsigned short value = 0;
    if (percent) {
        value = (unsigned short)percent * 164;
        if (value > MaxVolume)
            value = MaxVolume;
    }
    return value;
}

void limitMusicVolume(unsigned short left, unsigned short right)
{
    unsigned short limit = volumeSetting(gameSave.data.musicVolume);
    if (left > limit)
        left = limit;
    if (right > limit)
        right = limit;
    setMusicVolume(left, right);
}

void setEffectsVolume(unsigned short left, unsigned short right)
{
    gameAudio->setEffectsVolume(left);
}
