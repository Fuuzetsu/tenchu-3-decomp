#include "ambient_sound.h"
#include "camera_control.h"
#include "fade.h"
#include "linkage.h"

extern "C" int abs(int value);
DATA_SECTION float stage3Falloff = 0.010798f;
DATA_SECTION float cameraFalloff = 0.010798f;

// Subtract in the original unsigned fields. Wrapped values are silenced.
#define LOWER_LEVEL(level) \
    if (level) { \
        level -= 0x500; \
        if (level >= 0x4000) \
            level = 0; \
        else \
            ++remaining; \
    }

#define FADE_CUE(flag) \
    delta = abs(getTimer(SessionFrames) - ambient->levelFrame); \
    if (delta > 10) { \
        int remaining = 0; \
        LOWER_LEVEL(ambient->left); \
        LOWER_LEVEL(ambient->right); \
        if (remaining) { \
            setAmbientLevels(ambient->channel, ambient->left, ambient->right); \
            ambient->levelFrame = getTimer(SessionFrames); \
        } else { \
            flag = 0; \
        } \
    }

void updateStage3Sound(void *data)
{
    AmbientCue *ambient = (AmbientCue *)data;
    Actor *hero;
    float distance;
    unsigned short levelL, levelR;
    unsigned delta;
    if (!ambient->active) {
        unregisterAmbient(ambient);
        resetAmbientChannel(ambient->channel);
        destroyTask((Task *)data);
        return;
    }
    hero = playerActors[0];
    if (stageActors.hitFlags & 1) {
        ambient->levelFrame -= 100;
        ambient->phase = 2;
    }
    switch (ambient->phase) {
    case 0:
        distance = distanceSquared(&ambient->position, &hero->position);
        if (distance <= 1800 * 1800) {
            pointLevels(&levelL, &levelR, &ambient->source, &playerActors[0]->position, stage3Falloff);
            if (playPointSound(3118, &ambient->source, &playerActors[0]->position) == -1)
                return;
            ambient->left = levelL;
            ambient->right = levelR;
            ambient->played = getTimer(SessionFrames);
            ambient->levelFrame = ambient->played;
            ++ambient->phase;
        }
        break;
    case 1:
        distance = distanceSquared(&ambient->position, &hero->position);
        if (distance <= 2000 * 2000) {
            delta = abs(getTimer(SessionFrames) - ambient->played);
            if (delta >= 440) {
                if (playPointSound(3118, &ambient->source, &hero->position) == -1)
                    return;
                ambient->played = getTimer(SessionFrames);
            }
            delta = abs(getTimer(SessionFrames) - ambient->levelFrame);
            if (delta > 10) {
                pointLevels(&levelL, &levelR, &ambient->source, &hero->position, stage3Falloff);
                if (ambient->left == levelL && ambient->right == levelR) {
                    ambient->levelFrame = getTimer(SessionFrames);
                    return;
                }
                setAmbientLevels(ambient->channel, levelL, levelR);
                ambient->left = levelL;
                ambient->right = levelR;
                ambient->levelFrame = getTimer(SessionFrames);
            }
        } else {
            ambient->phase = 0;
        }
        break;
    case 2:
        FADE_CUE(ambient->active);
        break;
    }
}

void startStage3Sound()
{
    AmbientCue *sound = (AmbientCue *)createTask(updateStage3CameraSound, 32000, sizeof(AmbientCue), "03:02");
    registerAmbient(sound);
    sound->cameraDone = 0;
    sound->position.x = 6180;
    sound->position.y = -500;
    sound->position.z = -10070;
    sound->position.w = 1;
    sound->source.x = 6180;
    sound->source.y = -410;
    sound->source.z = -10070;
    sound->source.w = 1;
    ambientCameraEye.x = 0;
    ambientCameraEye.y = 0;
    ambientCameraEye.z = 0;
    ambientCameraEye.w = 1;
    sound->playing = 0;
    sound->channel = 21;
    resetAmbientChannel(sound->channel);
}

void updateStage3CameraSound(void *data)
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
    switch (ambient->phase) {
    case 0:
        distance = distanceSquared(&ambient->position, &hero->position);
        if (distance <= 1900 * 1900 || (ambientCameraFlags & 1)) {
            startCameraEvent(0, 1, &ambient->cameraDone, &ambientCameraEye, 1);
            setGameplaySuspension(1);
            gameAudio->setListener(3);
            ++ambient->phase;
        }
        break;
    case 1: {
        ApiVector3 location = *(ApiVector3 *)&cameraControllers[0]->camera->eye;
        ApiVector3 direction = *(ApiVector3 *)&cameraControllers[0]->camera->target - location;
        apiNormalize3(&direction, &direction);
        location.x = -location.x;
        direction.x = -direction.x;
        gameAudio->moveListener(location);
        gameAudio->turnListener(direction, ApiVector3(0, -1, 0));
        if (ambient->cameraDone) {
            startFade(60, ToBlack);
            stageActors.groupActive[1] = 0;
            gameAudio->setListener(0);
            ++ambient->phase;
        } else {
            switch (ambient->playing) {
            case 0:
                distance = distanceSquared(&ambient->source, &ambientCameraEye);
                if (distance <= 1800 * 1800) {
                    pointLevels(&levelL, &levelR, &ambient->source, &ambientCameraEye, cameraFalloff);
                    if (playPointSound(3118, &ambient->source, &ambientCameraEye) == -1)
                        return;
                    ambient->left = levelL;
                    ambient->right = levelR;
                    ambient->played = getTimer(SessionFrames);
                    ambient->levelFrame = ambient->played;
                    ++ambient->playing;
                }
                break;
            case 1:
                delta = abs(getTimer(SessionFrames) - ambient->played);
                if (delta >= 440) {
                    if (playPointSound(3118, &ambient->source, &playerActors[0]->position) == -1)
                        return;
                    ambient->played = getTimer(SessionFrames);
                }
                delta = abs(getTimer(SessionFrames) - ambient->levelFrame);
                if (delta > 10) {
                    pointLevels(&levelL, &levelR, &ambient->source, &ambientCameraEye, cameraFalloff);
                    if (ambient->left == levelL && ambient->right == levelR) {
                        ambient->levelFrame = getTimer(SessionFrames);
                        break;
                    }
                    setAmbientLevels(ambient->channel, levelL, levelR);
                    ambient->left = levelL;
                    ambient->right = levelR;
                    ambient->levelFrame = getTimer(SessionFrames);
                }
                break;
            }
        }
        break;
    }
    case 2:
        if (fadeComplete()) {
            setGameplaySuspension(0);
            endCameraEvent(0);
            startFade(60, FromBlack);
            resumeStage3Sound(ambient);
        } else if (ambient->playing) {
            FADE_CUE(ambient->playing);
        }
        break;
    case 3:
        if (heldButtons[1] & Back) {
            ambient->phase = 0;
            ambient->playing = 0;
            ambient->cameraDone = 0;
        }
        break;
    }
}

void resumeStage3Sound(AmbientCue *sound)
{
    sound->phase = 0;
    sound->lastFrame = 0;
    sound->ticks = 0;
    sound->source.x = 6180;
    sound->source.y = -410;
    sound->source.z = -10070;
    sound->source.w = 1;
    sound->channel = 21;
    sound->update = updateStage3Sound;
}
