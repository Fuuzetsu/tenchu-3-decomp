#include "ambient_sound.h"
#include "linkage.h"

extern "C" int abs(int value);

DATA_SECTION float waterfallPoints[9] = {
    11500, -3875, -6602,
    2480, -5400, -17299,
    4103, -5400, -19125.43f
};
DATA_SECTION float waterfallFalloff = 0.010798f;
DATA_SECTION unsigned short stage17Sounds[2] = {3553, 3554};
DATA_SECTION Vec4 ambientCameraEye = {};

void startWaterfallSounds()
{
    AmbientCue *current;
    int i;
    unsigned short channel = 22;
    for (i = 0; i < 3; ++i) {
        current = (AmbientCue *)createTask(updateWaterfallSound, 32000, sizeof(AmbientCue), "04:WF");
        current->group = 17;
        current->alternate = updateWaterfallSound;
        registerAmbient(current);
        current->position.x = waterfallPoints[i * 3];
        current->position.y = waterfallPoints[i * 3 + 1];
        current->position.z = waterfallPoints[i * 3 + 2];
        current->position.w = 1;
        current->channel = channel;
        --channel;
    }
}

void updateWaterfallSound(void *data)
{
    AmbientCue *ambient = (AmbientCue *)data;
    Actor *hero;
    float distance;
    unsigned short levelL, levelR;
    unsigned delta;
    if (!ambient->active) {
        unregisterAmbient(ambient);
        destroyTask((Task *)data);
        return;
    }
    hero = playerActors[0];
    if (getGameMode() != InMission) {
        ambient->phase = 0;
        return;
    }
    switch (ambient->phase) {
    case 0:
        distance = distanceSquared(&ambient->position, &hero->position);
        if (distance <= 1800 * 1800) {
            pointLevels(&levelL, &levelR, &ambient->position, &hero->position, waterfallFalloff);
            playPointSound(3132, &ambient->position, &hero->position);
            ambient->left = levelL;
            ambient->right = levelR;
            ambient->played = getTimer(SessionFrames);
            ambient->ticks = 0;
            ++ambient->phase;
        }
        break;
    case 1:
        delta = abs(getTimer(SessionFrames) - ambient->played);
        if (delta >= 100) {
            playPointSound(3132, &ambient->position, &hero->position);
            ambient->played = getTimer(SessionFrames);
        }
        ++ambient->ticks;
        ambient->ticks &= 15;
        if (!ambient->ticks) {
            distance = distanceSquared(&ambient->position, &hero->position);
            if (distance > 2000 * 2000) {
                ambient->phase = 0;
                return;
            }
            pointLevels(&levelL, &levelR, &ambient->position, &hero->position, waterfallFalloff);
            if (ambient->left == levelL && ambient->right == levelR)
                return;
            setAmbientLevels(ambient->channel, levelL, levelR);
            ambient->left = levelL;
            ambient->right = levelR;
        }
        break;
    }
}

void startStage17Sound()
{
    AmbientCue *sound = (AmbientCue *)createTask(updateStage17Sound, 32000, sizeof(AmbientCue), "17:00");
    registerAmbient(sound);
    sound->cameraDone = 0;
    sound->position.x = 1860;
    sound->position.y = -1100;
    sound->position.z = -2660;
    sound->position.w = 1;
    sound->source.x = 2200;
    sound->source.y = -400;
    sound->source.z = -2660;
    sound->source.w = 1;
    ambientCameraEye.x = 0;
    ambientCameraEye.y = 0;
    ambientCameraEye.z = 0;
    ambientCameraEye.w = 1;
    sound->playing = 0;
    sound->channel = 21;
    resetAmbientChannel(sound->channel);
}

void updateStage17Sound(void *data)
{
    AmbientCue *ambient = (AmbientCue *)data;
    Actor *hero;
    float distance;
    unsigned short levelL, levelR;
    if (!ambient->active) {
        resetAmbientChannel(ambient->channel);
        unregisterAmbient(ambient);
        destroyTask((Task *)data);
        return;
    }
    hero = playerActors[0];
    switch (ambient->phase) {
    case 0:
        distance = distanceSquared(&ambient->position, &hero->position);
        if (distance <= 250 * 250) {
            if (stageActors.alertLevel == 0 || stageActors.alertLevel == 1) {
                playPlayerSoundAt(stage17Sounds[randomBelow(2)], &levelL, &levelR, &ambient->source);
                ambient->ticks = 0;
                ++ambient->phase;
            } else {
                ambient->active = 0;
            }
        }
        break;
    case 1:
        if (ambient->ticks > 600)
            ambient->active = 0;
        ++ambient->ticks;
        break;
    }
}
