#include "audio_api.h"

extern "C" {
int __stdcall setBufferPosition(void *buffer, float x, float y, float z, unsigned mode);
int __stdcall setBufferMinDistance(void *buffer, float distance, unsigned mode);
int __stdcall setBufferMaxDistance(void *buffer, float distance, unsigned mode);
int __stdcall setBufferRolloff(void *buffer, float factor, unsigned mode);
int __stdcall routeBuffer(void *buffer, MixBins *bins);
int __stdcall mixBuffer(void *buffer, MixBins *bins);
}

unsigned sessionMilliseconds();
const int AudioError = (int)0x80004005;

void SoundEffect::setPosition(float x, float y, float z)
{
    if (!buffer)
        return;
    lock();
    setBufferPosition(buffer, x, y, z, 1);
    mixer->markChanged();
    unlock();
}

#define DISTANCE_CONTROL(method, api)                \
    int SoundEffect::method(float value)             \
    {                                                \
        if (!buffer)                                 \
            return AudioError;                       \
        lock();                                      \
        mixer->markChanged();                        \
        int result = api(buffer, value, 1);           \
        unlock();                                    \
        return result;                               \
    }

DISTANCE_CONTROL(setMinDistance, setBufferMinDistance)
DISTANCE_CONTROL(setMaxDistance, setBufferMaxDistance)
DISTANCE_CONTROL(setRolloff, setBufferRolloff)

int SoundEffect::setPan(int pan)
{
    if (!buffer)
        return AudioError;
    if (!stereo)
        return AudioError;
    if (pan < -6400 || pan > 6400)
        return AudioError;

    lock();
    int volumeL, rightGain, panCenter;
    if (pan == 0) {
        volumeL = 0;
        rightGain = 0;
        panCenter = 0;
    } else if (pan < 0) {
        volumeL = 0;
        rightGain = 0 - (-pan);
        panCenter = 0 - (-pan * 2) > -6400 ? 0 - (-pan * 2) : -6400;
    } else if (pan > 0) {
        volumeL = 0 - pan;
        rightGain = 0;
        panCenter = 0 - pan * 2 > -6400 ? 0 - pan * 2 : -6400;
    }

    MixLevel pairs[] = {
        {6, volumeL}, {7, rightGain}, {8, volumeL}, {9, rightGain}, {2, panCenter}
    };
    MixBins bins = {5, pairs};
    int result = mixBuffer(buffer, &bins);
    unlock();
    return result;
}

int SoundEffect::setSpatial(bool enabled)
{
    int result;
    lock();
    spatial = enabled;
    if (enabled) {
        MixLevel pairs[] = {{6, 0}, {8, 0}, {7, 0}, {9, 0}, {2, 0}, {10, 0}, {3, 0}};
        MixBins bins = {7, pairs};
        result = routeBuffer(buffer, &bins);
    } else {
        MixLevel pairs[] = {{6, 0}, {8, 0}, {7, 0}, {9, 0}, {2, 0}, {3, 0}};
        MixBins bins = {6, pairs};
        result = routeBuffer(buffer, &bins);
    }
    unlock();
    return result;
}

bool SoundEffect::fade(int milliseconds)
{
    if (fading)
        return false;
    lock();
    fading = true;
    fadeLevel = 0;
    fadeTime = milliseconds;
    fadeStart = sessionMilliseconds();
    unlock();
    return true;
}

int SoundEffect::requestStop()
{
    if (!buffer)
        return AudioError;
    lock();
    if (!fading)
        fade(200);
    unlock();
    return 0;
}

void __stdcall soundCallback(void *context, unsigned event, unsigned status)
{
    SoundEffect *effect = (SoundEffect *)context;
    if (status == 0 && event == 1) {
        effect->lock();
        effect->requestStop();
        effect->unlock();
    }
}
