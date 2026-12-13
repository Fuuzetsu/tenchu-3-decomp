#include "ambient_sound.h"

float ambientLevels(SoundLocations *positions, unsigned short *left, unsigned short *right, float scale)
{
    unsigned short levelL, levelR;
    float output = MaxVolume;
    float dist = distanceSquared(&positions->listener, &positions->source);
    output -= dist * scale;
    if (output < 0)
        output = 0;
    else if (output > MaxVolume)
        output = MaxVolume;
    levelR = (unsigned short)output;
    levelL = (unsigned short)output;
    *left = levelL;
    *right = levelR;
    return dist;
}

void pointLevels(unsigned short *left, unsigned short *right, const Vec4 *source, const Vec4 *listener, float scale)
{
    unsigned short levelL = 0, levelR = 0;
    SoundLocations locations;
    copyVector(&locations.listener, listener);
    locations.heading = 0;
    copyVector(&locations.source, source);
    ambientLevels(&locations, &levelL, &levelR, scale);
    *left = levelL;
    *right = levelR;
}

int playPointSound(int sound, const Vec4 *source, const Vec4 *listener)
{
    int levelL = 0, levelR = 0;
    SoundLocations locations;
    copyVector(&locations.listener, listener);
    locations.heading = 0;
    copyVector(&locations.source, source);
    if (playLocatedSound(sound, &locations, &levelL, &levelR) > 1500)
        return -1;
    return 1;
}

void playPlayerSoundAt(int sound, unsigned short *left, unsigned short *right, const Vec4 *source)
{
    int levelL = 0, levelR = 0;
    SoundLocations locations;
    copyVector(&locations.listener, &playerActors[0]->position);
    locations.heading = playerActors[0]->rotation.y;
    copyVector(&locations.source, source);
    playLocatedSound(sound, &locations, &levelL, &levelR);
    *left = (unsigned short)levelL;
    *right = (unsigned short)levelR;
}

void riverLevels(unsigned short *left, unsigned short *right, float distance, short radius, float scale)
{
    float attenuation = distance - radius;
    if (attenuation < 0)
        attenuation = 0;
    float attenuated = MaxVolume;
    attenuated -= attenuation * scale;
    if (attenuated < 0)
        attenuated = 0;
    *left = (unsigned short)attenuated;
    *right = (unsigned short)attenuated;
}

float nearestRiverPoint(Vec4 *out, const Vec4 *listener, const Vec4 *start, const Vec4 *end)
{
    Vec4 segment, local, step, remainder;
    subtractPosition(&segment, start, end);
    subtractPosition(&local, listener, end);
    float t = dotXYZ(&segment, &local) / lengthSquared(&segment);
    if (t > 1) {
        copyVector(out, start);
        return distanceXYZ(start, listener);
    }
    if (t < 0) {
        copyVector(out, end);
        return distanceXYZ(end, listener);
    }
    scaleXYZ(&step, &segment, t);
    addDisplacement(out, end, &step);
    subtractPosition(&remainder, &step, &local);
    return length(&remainder);
}

void hiveLevels(unsigned short *left, unsigned short *right, float scale, float distance)
{
    float volume = MaxVolume;
    volume -= distance * scale;
    if (volume < 0)
        volume = 0;
    *left = (unsigned short)volume;
    *right = (unsigned short)volume;
}
