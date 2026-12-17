#include "audio.h"
#include "body_list.h"
#include "enemy.h"
#include "enemy_playback.h"
#include "linkage.h"
#include "model.h"
#include "save.h"
#include "screen.h"
#include "skill_demo.h"
#include "view.h"

DATA_SECTION PlayerAlertFrame alertFrames[PlaybackFrames] = {};
DATA_SECTION int viewPlaybackFrame = 0;
DATA_SECTION int playerAlert[2] = {};
DATA_SECTION float nearestEnemyDistance[2] = {};
DATA_SECTION Vec4 enemyLightColor = {0.8f, 0.8f, 0.82f, 1.0f};
DATA_SECTION short defeatSounds[ModelResourceCount] = {
    0, 0, 0, 3725, 0, 0, 0, 3567, 0, 0, 3818, 3818, 3439, 3457, 3457, 3361,
    3168, 3168, 3309, 3252, 3506, 3383, 3043, 3063, 0, 3327, 3327, 3343, 0, 3813, 3043, 3488,
    3760, 3760, 3760, 0, 3715, 3410, 3669, 3669, 3224, 0, 3150, 0, 0, 3589, 3605, 3093,
    3093, 3093, 0, 3646, 3646, 0, 0, 0, 0, 0, 0, 3619, 0, 3531, 3556, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 3957, 3975, 3911, 3939, 0
};

void recordPlayerAlert()
{
    PlayerAlertFrame *record = &alertFrames[recordingFrame];
    record->distance = nearestEnemyDistance[1];
    record->alert = (signed char)playerAlert[1];
}

void playPlayerAlert()
{
    PlayerAlertFrame *record = &alertFrames[viewPlaybackFrame];
    nearestEnemyDistance[1] = record->distance;
    playerAlert[1] = record->alert;
}

void updateEnemyMaster(void *task)
{
    struct {
        Actor *source;
        short sound;
        float distance;
        Actor *target;
        int alert[3];
        int previousAlert;
        Actor *actor;
        int i;
        EnemyMaster *control;
        int side;
    } s;
    s.control = (EnemyMaster *)task;
    s.actor = 0;
    s.target = 0;
    s.alert[0] = 0;
    s.alert[1] = 0;
    s.alert[2] = 0;
    if (demoFlags & 1)
        return;

    if (inputCodes & ReviveActors) {
        for (s.i = 0; s.i < stageActors.count; ++s.i) {
            s.actor = stageActors.actors[s.i];
            if (s.actor && (s.actor->flags & ActorReady) && s.actor->alertState == 16)
                reviveEnemy(s.actor);
        }
        inputCodes &= ~ReviveActors;
    }
    if (inputCodes & ToggleMode) {
        if (!enemyMode)
            enemyMode = 2;
        else
            enemyMode = 0;
        inputCodes &= ~ToggleMode;
    }
    if (!(missionFlags & 2))
        setContactRanges(450.0f, 0.0f);
    else
        setContactRanges(500.0f, 0.0f);

    // Both player bits must be set. A missing second side in single
    // player always counts as defeated. Bit two latches the response.
    stageActors.playerEventFlags &= ~3;
    if (playerActors[0] && defeatState(playerActors[0]) != 1)
        stageActors.playerEventFlags |= 1;
    if (gameFlags & SplitScreen) {
        if (playerActors[1] && defeatState(playerActors[1]) != 1)
            stageActors.playerEventFlags |= 2;
    } else {
        stageActors.playerEventFlags |= 2;
    }
    if ((stageActors.playerEventFlags & 3) == 3) {
        if (!(stageActors.playerEventFlags & 4)) {
            if (missionFlags & 2) {
                if (gameSave.data.difficulty <= 0) {
                    controlLocks |= 8;
                    if (pendingDefeatSource && pendingDefeatSource->health == 0.0f) {
                        defeatSource = 0;
                        goto standardDefeat;
                    }
                }
                if (defeatSource) {
                    if (defeatSource->category <= 9000) {
                        if (pendingDefeatSource) {
                            defeatSource = pendingDefeatSource;
                            resetDefeatSource(defeatSource);
                        } else {
                            goto standardDefeat;
                        }
                    }
                } else {
                    if (pendingDefeatSource) {
                        defeatSource = pendingDefeatSource;
                        resetDefeatSource(defeatSource);
                    } else {
                        goto standardDefeat;
                    }
                }
                defeatSource->behaviorPhase = 0;
                defeatSource->behaviorTimer = 0;
                if (defeatSource->lighting.modelId != 20)
                    s.sound = defeatSounds[defeatSource->lighting.modelId];
                else if (defeatSource->type->character != 41)
                    s.sound = 3506;
                else
                    s.sound = 3505;
                if (s.sound)
                    playEffect(s.sound, 0);
                stageActors.playerEventFlags |= 4;
                defeatSource->flags |= 0x400;
            } else {
            standardDefeat:
                if (defeatSource) {
                    s.source = defeatSource;
                    s.sound = defeatSounds[s.source->lighting.modelId];
                    if (s.sound)
                        playEffect(s.sound, 0);
                }
                if (!(gameFlags & SplitScreen))
                    requestActorAction(playerActors[0], 1);
                else
                    requestActorAction(playerActors[0], 4);
                stageActors.playerEventFlags |= 4;
            }
        } else {
            if ((missionFlags & 2) && pendingDefeatSource) {
                if (gameSave.data.difficulty <= 0) {
                    if (pendingDefeatSource->health != 0.0f)
                        playDefeatResponse(pendingDefeatSource, gameFlags & Timing50Hz ? 75 : 90);
                } else {
                    playDefeatResponse(pendingDefeatSource, gameFlags & Timing50Hz ? 75 : 90);
                }
            }
        }
    }

    setLight(30, &primaryCamera->eye, &enemyLightColor, 800.0f, 1, 1);
    s.previousAlert = stageActors.alertLevel;
    stageActors.unknown29c = 0;
    stageActors.unknown29e = 0;
    for (s.i = 0; s.i < 4; ++s.i) {
        if (stageActors.noiseTime[s.i] > 0) {
            --stageActors.noiseTime[s.i];
        } else if (!stageActors.noiseTime[s.i]) {
            stageActors.noiseActive[s.i] = 0;
            stageActors.noiseTime[s.i] = -1;
            if (stageActors.noiseIndex > 0)
                --stageActors.noiseIndex;
        }
    }

    s.alert[0] = s.alert[1] = 1;
    if ((gameFlags & SplitScreen) && currentStage < 20 && playerActors[0] && playerActors[1]) {
        s.distance = distanceXYZ(&playerActors[0]->position, &playerActors[1]->position);
        if (s.distance < nearestEnemyDistance[0])
            nearestEnemyDistance[0] = s.distance;
        if (s.distance < nearestEnemyDistance[1])
            nearestEnemyDistance[1] = s.distance;
        s.alert[0] = 1;
        s.alert[1] = 1;
    }
    for (s.i = 0; s.i < stageActors.count; ++s.i) {
        s.actor = stageActors.actors[s.i];
        if (s.actor && (s.actor->flags & ActorReady)) {
            if (s.actor->flags9c) {
                if (s.actor->lighting.modelId != 71) {
                    ++s.actor->puppetTimer;
                    if (s.actor->puppetTimer > (gameFlags & Timing50Hz ? 400 : 480) ||
                        s.actor->playerDistance[0] >= 1000.0f || (s.actor->stateFlags & 0x80) ||
                        (s.actor->stateFlags & 0x8000)) {
                        s.actor->flags9c = 0;
                        s.actor->puppetTimer = stageActors.puppetActive = 0;
                    }
                } else {
                    --stageActors.dogTimer;
                    if (stageActors.dogTimer < 0) {
                        s.actor->removeRequested = 1;
                        spawnChangeEffect(&s.actor->position, 30);
                    }
                    s.actor->combatFlags |= TargetVisible;
                }
            }
            if (s.actor->type->character != 3 && !(s.actor->stateFlags & 0x8000) && s.actor->health >= 1.0f) {
                if (s.actor->playerDistance[0] < nearestEnemyDistance[0])
                    nearestEnemyDistance[0] = s.actor->playerDistance[0];
                if (gameFlags & SplitScreen) {
                    if (s.actor->playerDistance[1] < nearestEnemyDistance[1])
                        nearestEnemyDistance[1] = s.actor->playerDistance[1];
                }
            }
            if (!(s.actor->combatFlags & RestoreRegistration) && s.actor->alertState != 16) {
                if (!(gameFlags & SplitScreen) && s.actor->lighting.modelId == 71) {
                    if (s.alert[0] != 8)
                        s.alert[0] = s.alert[1] = 2;
                    continue;
                }
                s.target = s.actor->enemyTarget;
                s.side = s.target->playerIndex;
                if (s.side != 0 && s.side != 1)
                    s.side = 2;
                // Stage 24 shares every alert. Elsewhere state two can
                // spread between players, while four and eight use the target.
                if (currentStage == 24) {
                    switch (s.actor->alertState) {
                    case 8:
                        s.alert[0] = s.alert[1] = 8;
                        break;
                    case 4:
                        if (s.alert[0] == 1 || !s.alert[0] || s.alert[1] == 1 || !s.alert[1])
                            s.alert[0] = s.alert[1] = 4;
                        break;
                    case 2:
                        if (s.alert[0] != 8 || s.alert[1] != 8)
                            s.alert[0] = s.alert[1] = 2;
                        break;
                    case 0: case 1:
                        if (!s.alert[0] || !s.alert[1])
                            s.alert[0] = s.alert[1] = 1;
                    }
                } else {
                    switch (s.actor->alertState) {
                    case 8:
                        s.alert[s.side] = 8;
                        break;
                    case 4:
                        if (s.alert[s.side] == 1 || !s.alert[s.side])
                            s.alert[s.side] = 4;
                        break;
                    case 2:
                        if (s.alert[0] != 8)
                            s.alert[0] = 2;
                        if ((gameFlags & SplitScreen) && s.alert[1] != 8)
                            s.alert[1] = 2;
                        break;
                    case 0: case 1:
                        if (!s.alert[s.side])
                            s.alert[s.side] = 1;
                    }
                }
            }
        }
    }
    stageActors.alertLevel = (unsigned short)(s.alert[0] > s.alert[1] ? s.alert[0] : s.alert[1]);
    playerAlert[0] = s.alert[0];
    playerAlert[1] = s.alert[1];
    if (onlineSessionActive()) {
        if (isSessionHost())
            recordPlayerAlert();
        else
            playPlayerAlert();
    }
    for (s.i = 0; s.i < 8; ++s.i) {
        if (stageActors.voiceCooldowns[s.i] > 0)
            --stageActors.voiceCooldowns[s.i];
    }
    if (enemyShutdown)
        destroyTask(s.control);
}
