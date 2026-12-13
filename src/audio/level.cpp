#include "audio_api.h"
#include "linkage.h"

extern "C" int __stdcall setBufferVolume(void *buffer, int volume);
float log10(float value);

extern DATA_SECTION const float stereoGain = 0.3f;
extern DATA_SECTION const float positionalGain = 1.0f;

int lowerLevel(const int &a, const int &b)
{
    return a < b ? a : b;
}

int higherLevel(const int &a, const int &b)
{
    return a > b ? a : b;
}

int clampLevel(const int &low, const int &value, const int &high)
{
    return lowerLevel(higherLevel(low, value), high);
}

void SoundEffect::setLevel(int value)
{
    level = value;
    applyLevel();
}

int SoundEffect::setFadeLevel(int value)
{
    fadeLevel = value;
    return applyLevel();
}

int SoundEffect::applyLevel()
{
    if (level > 0)
        level = 0;
    if (level < -6400)
        level = -6400;
    if (mixerLevel > 0)
        mixerLevel = 0;
    if (mixerLevel < -6400)
        mixerLevel = -6400;
    if (fadeLevel > 0)
        fadeLevel = 0;
    if (fadeLevel < -6400)
        fadeLevel = -6400;

    float gain = (level + 6400) / 6400.0f;
    float masterGain = (mixerLevel + 6400) / 6400.0f;
    float fadeGain = (fadeLevel + 6400) / 6400.0f;
    gain *= masterGain * fadeGain * (stereo ? stereoGain : positionalGain);
    int db;
    if (gain != 0.0f)
        db = clampLevel(-10000, (int)(log10(gain) * 2000.0f), 0);
    else
        db = -6400;
    return setBufferVolume(buffer, db);
}
