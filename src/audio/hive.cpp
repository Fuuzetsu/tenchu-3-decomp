#include "ambient_sound.h"

extern "C" int abs(int value);

void startHiveSounds(int count, int delay, unsigned short channel, unsigned short sound,
                     unsigned interval, const float *points)
{
    HiveSound *current = 0;
    for (int i = 0; i < count; ++i) {
        current = (HiveSound *)createTask(updateHiveSound, 1, sizeof(HiveSound), "BeeHi");
        current->group = 17;
        registerAmbient(current);
        current->position.x = points[i * 3];
        current->position.y = points[i * 3 + 1];
        current->position.z = points[i * 3 + 2];
        current->position.w = 1;
        current->delay = delay;
        current->lastFrame = getTimer(SessionFrames);
        current->played = 0;
        current->channel = channel;
        current->ownsChannel = 0;
        current->sound = sound;
        current->interval = interval;
    }
    // All hives in a stage share one channel. The last task owns it.
    current->ownsChannel = 1;
    resetAmbientChannel(current->channel);
}

void updateHiveSound(void *data)
{
    HiveSound *sound = (HiveSound *)data;
    unsigned short levelL, levelR;
    Actor *hero;
    float dist;
    if (!sound->active) {
        if (sound->ownsChannel)
            resetAmbientChannel(sound->channel);
        unregisterAmbient(sound);
        destroyTask((Task *)data);
        return;
    }
    if (getGameMode() != InMission) {
        if (getGameMode() == InCutscene)
            sound->delay = 0;
        sound->phase = 0;
        return;
    }
    if (!areaIsActive(&sound->position, 0)) {
        sound->delay = 180;
        sound->phase = 0;
        return;
    }
    hero = playerActors[0];
    switch (sound->phase) {
    case 0:
        if (abs(sound->lastFrame - getTimer(SessionFrames)) < sound->delay)
            break;
        dist = distanceXYZ(&sound->position, &hero->position);
        sound->lastFrame = getTimer(SessionFrames);
        if (dist > 1000) {
            if (dist > 2000)
                sound->delay = 180;
            else
                sound->delay = 10;
            break;
        }
        hiveLevels(&levelL, &levelR, 10.798f, dist);
        if (playPointSound(sound->sound, &sound->position, &hero->position) == -1)
            break;
        sound->played = sound->lastFrame;
        ++sound->phase;
        break;
    case 1:
        if (abs(sound->lastFrame - getTimer(SessionFrames)) < 7)
            break;
        dist = distanceXYZ(&sound->position, &hero->position);
        hiveLevels(&levelL, &levelR, 10.798f, dist);
        if (!(levelL | levelR))
            levelL = levelR = 1;
        setAmbientLevels(sound->channel, levelL, levelR);
        sound->lastFrame = getTimer(SessionFrames);
        if ((unsigned)abs(sound->played - getTimer(SessionFrames)) >= sound->interval) {
            if (dist > 1000) {
                sound->lastFrame = getTimer(SessionFrames);
                sound->delay = 1;
                sound->phase = 0;
                break;
            }
            hiveLevels(&levelL, &levelR, 10.798f, dist);
            if (!(levelL | levelR))
                levelL = levelR = 1;
            if (playPointSound(sound->sound, &sound->position, &hero->position) == -1)
                break;
            sound->lastFrame = getTimer(SessionFrames);
            sound->played = sound->lastFrame;
        }
        break;
    }
}
