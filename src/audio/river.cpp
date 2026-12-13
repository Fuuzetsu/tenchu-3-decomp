#include "ambient_sound.h"

extern "C" int abs(int value);

void startRiverSounds(int count, int delay, const RiverSegment *list)
{
    RiverSound *current;
    for (int i = 0; i < count; ++i) {
        current = (RiverSound *)createTask(updateRiverSound, 1, sizeof(RiverSound), "SEriv");
        current->group = 17;
        current->alternate = updateRiverSound;
        registerAmbient(current);
        current->segment = list;
        current->start.x = list->startX;
        current->start.z = list->startZ;
        current->end.x = list->endX;
        current->end.z = list->endZ;
        current->end.y = current->start.y = list->height;
        current->start.w = 1;
        current->end.w = 1;
        orderRiverEnds(current);
        current->played = 0;
        current->channel = list->channel & 0x7fff;
        if (!(list->channel & 0x8000)) {
            resetAmbientChannel(current->channel);
            current->ownsChannel = 1;
        } else {
            current->ownsChannel = 0;
        }
        current->delay = delay;
        current->lastFrame = getTimer(SessionFrames);
        ++list;
    }
}

void updateRiverSound(void *data)
{
    RiverSound *sound = (RiverSound *)data;
    unsigned short levelL, levelR;
    Actor *hero;
    float dist;
    Vec4 nearest;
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
    hero = playerActors[0];
    switch (sound->phase) {
    case 0:
        if (abs(sound->lastFrame - getTimer(SessionFrames)) < sound->delay)
            break;
        dist = nearestRiverPoint(&nearest, &hero->position, &sound->start, &sound->end);
        sound->lastFrame = getTimer(SessionFrames);
        if (dist > 1000) {
            if (dist > 2000)
                sound->delay = 180;
            else
                sound->delay = 10;
            break;
        }
        riverLevels(&levelL, &levelR, dist, sound->segment->radius, 30);
        if (levelL + levelR)
            playFixedEffect(sound->segment->sound, sound->channel, levelL, levelR);
        sound->played = sound->lastFrame;
        ++sound->phase;
        break;
    case 1:
        if (abs(sound->lastFrame - getTimer(SessionFrames)) < 7)
            break;
        dist = nearestRiverPoint(&nearest, &hero->position, &sound->start, &sound->end);
        riverLevels(&levelL, &levelR, dist, sound->segment->radius, 30);
        if (!(levelL | levelR))
            levelL = levelR = 1;
        setAmbientLevels(sound->channel, levelL, levelR);
        sound->lastFrame = getTimer(SessionFrames);
        if ((unsigned)abs(sound->played - getTimer(SessionFrames)) >= sound->segment->interval) {
            if (dist > 1000) {
                sound->lastFrame = getTimer(SessionFrames);
                sound->delay = 1;
                sound->phase = 0;
                break;
            }
            riverLevels(&levelL, &levelR, dist, sound->segment->radius, 30);
            if (!(levelL | levelR))
                levelL = levelR = 1;
            playPointSound(sound->segment->sound, &nearest, &hero->position);
            sound->lastFrame = getTimer(SessionFrames);
            sound->played = sound->lastFrame;
        }
        break;
    }
}

// The game sorts each component independently, even on diagonals.
void orderRiverEnds(RiverSound *sound)
{
    for (int i = 0; i < 3; ++i) {
        if (sound->low[i] > sound->high[i]) {
            float swap = sound->high[i];
            sound->high[i] = sound->low[i];
            sound->low[i] = swap;
        }
    }
}
