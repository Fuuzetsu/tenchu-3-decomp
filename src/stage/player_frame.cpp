#include "player_frame.h"
#include "actor_commands.h"
#include "camera_control.h"
#include "enemy.h"
#include "equipment.h"
#include "math_api.h"
#include "model_draw.h"
#include "pause.h"
#include "revival.h"
#include "save.h"
#include "scene_actor.h"
#include "screen.h"
#include "stage_control.h"

int suppressMenuRepeat();

#define READ_PLAYER_PAD()                                                                         \
    actor->buttons = remapButtons(stickButtons[actor->playerIndex], actor->playerIndex);             \
    actor->recentButtons = remapButtons(recentStickButtons[actor->playerIndex], actor->playerIndex); \
    actor->pressedButtons = remapButtons(stickPressed[actor->playerIndex], actor->playerIndex);      \
    actor->stickSpeed = stickSpeed[actor->playerIndex];                                             \
    actor->stickAxes.all = sticks[actor->playerIndex].all

#define CLEAR_PLAYER_PAD()                \
    actor->pressedButtons = 0;            \
    actor->recentButtons = 0;             \
    actor->buttons = 0;                   \
    actor->stickSpeed = 0;                \
    actor->stickAxes.all = 0x04040404

#define NEUTRAL_STICK 6.2831855f
#define STICK_HEADING() (stickHeading[actor->playerIndex] == NEUTRAL_STICK ? actor->lighting.rotation.y \
                          : wrapAngle(actor->stickCameraHeading - stickHeading[actor->playerIndex]))

void updateStagePlayer(void *data)
{
    Actor *actor = (Actor *)data;
    int change = 0;
    requestMode12Action(actor);
    if (controlLocks & (1 << actor->playerIndex)) {
        if (jointPlayback) {
            actor->pressedButtons = 0;
            actor->buttons = 0;
            actor->stickSpeed = 0;
            actor->stickAxes.all = 0x04040404;
        } else {
            CLEAR_PLAYER_PAD();
        }
        if (onlineSessionActive()) {
            if (playerFramesReady) {
                if (++playerReadIndex >= PlaybackFrames)
                    playerReadIndex = 0;
                --playerFramesReady;
            }
            ++playerFrameSteps;
        }
    } else {
        if (onlineSessionActive()) {
            if (isSessionHost()) {
                if (!remotePlayback)
                    return;
                if (actor->playerIndex == 1) {
                    // The remote player has already consumed its pad frame.
                } else {
                    READ_PLAYER_PAD();
                }
                ++playerFrameSteps;
            }
        } else {
            READ_PLAYER_PAD();
            if (gameSave.data.manualCamera[playerPort[actor->playerIndex]]) {
                if (actor->pressedButtons & WhiteButton)
                    actor->whiteButtonLatched ^= 1;
                if (actor->whiteButtonLatched)
                    actor->buttons |= WhiteButton;
            }
        }
        if (controlLocks & 32) {
            unsigned mask = ButtonY | WhiteButton | LeftTrigger | RightTrigger;
            actor->buttons &= ~mask;
            actor->recentButtons &= ~mask;
            actor->pressedButtons &= ~mask;
        }
    }
    if (suppressMenuRepeat() && !actor->playerIndex) {
        CLEAR_PLAYER_PAD();
        pressedButtons[actor->playerIndex] = 0;
        menuButtons[actor->playerIndex] = 0;
    }
    if (cameraState(actor->playerIndex) == 1) {
        actor->buttons &= ~15;
        actor->stickSpeed = 0;
        actor->stickAxes.all = 0x04040404;
    }

    // Keep the old camera basis while the player holds a direction across a cut.
    switch (actor->holdCameraHeading) {
    default: {
        int changed = cameraRegionChanged(actor->playerIndex);
        if (changed) {
            actor->holdCameraHeading = 1;
        } else {
            actor->stickCameraHeading = actorCameraHeading(actor);
            actor->lastStickHeading = stickHeading[actor->playerIndex];
            actor->stickHeading = STICK_HEADING();
        }
        break;
    }
    case 1: {
        float turn = absoluteValue(wrapAngle(actor->lastStickHeading - stickHeading[actor->playerIndex]));
        if (turn > 0.7853982f || !actor->stickSpeed) {
            actor->stickCameraHeading = actorCameraHeading(actor);
            actor->lastStickHeading = stickHeading[actor->playerIndex];
            actor->holdCameraHeading = 0;
        }
        actor->stickHeading = STICK_HEADING();
    }
    }

    switch (currentStage) {
    case 26: case 27:
        actor->lighting.viewDetail[0] = actor->lighting.viewDetail[1] = 0;
        break;
    default:
        actor->lighting.viewDetail[0] = actor->lighting.viewDetail[1] = 1;
        break;
    case 10: case 11: case 12: case 13: case 14: case 15:
        if (!(actor->stateFlags & 0x8000))
            playEnemyAmbient(actor);
        break;
    case 22: {
        float drain = gameFlags & Timing50Hz ? 0.00333f : 0.00277f;
        if (actor->health > drain + 1.0f) {
            actor->previousHealth = actor->health;
            actor->health -= drain;
            healthBeforeChange[actor->playerIndex] = actor->previousHealth;
            healthAfterChange[actor->playerIndex] = actor->health;
        }
    }
    }
    rechargeActor(actor);
    updateButtonB(actor);
    vectorToApi((ApiVector3 *)&actor->previousPosition, &actor->stagePosition);
    zeroVector(&actor->movement);
    updateActorTimers(actor);
    drainEquipmentHealth(actor);

    if (actor->type->character == 104 || actor->type->character == 105) {
        change = checkStageResponse(actor);
        if (!change && !(actor->stateFlags & 64)) {
            change = checkActorDamage(actor);
            if (!change) {
                change = checkActorEffect(actor);
                if (!change) {
                    change = checkActorItem(actor);
                    if (!change) {
                        change = checkBladeClash(actor);
                        if (!change)
                            readDirectionInput(actor, actor->playerIndex);
                    }
                }
            } else {
                actor->whiteButtonLatched = 0;
            }
        }
        if (change || inEffectAction(actor) || actor->action == 87 || actor->action == 53) {
            if (!(change & 8) && enemyExitActions[actor->type->character])
                enemyExitActions[actor->type->character](actor);
        }
    } else {
        if (!checkStageResponse(actor) && !(actor->stateFlags & 64)) {
            if (!checkActorDamage(actor)) {
                if (!checkActorEffect(actor) && !checkActorItem(actor) && !checkBladeClash(actor))
                    readDirectionInput(actor, actor->playerIndex);
            } else {
                actor->whiteButtonLatched = 0;
            }
        }
    }
    actor->flags &= ~0x4000000;
    updatePlayerLockOn(actor);
    actor->preAction(actor);
    actor->updateAction(actor);
    actor->postAction(actor);
    updateActorAnimation(actor);
    updateActorPosition(actor);
    actor->combatFlags &= ~0x100000;
    resolvePlayerContacts(actor);
    updateFallingActor(actor);
    if (actor->flags & 0x800) {
        if (actor->action == 80)
            actor->movement.x = actor->movement.z = 0.0f;
        actor->stateFlags |= 1;
        addPosition(&actor->lighting.position, &actor->movement);
        addPosition(&actor->stagePosition, &actor->movement);
    } else {
        actor->stateFlags &= ~1;
        moveOnTerrain(actor);
    }
    if (!(actor->flags & ActorRemoved)) {
        actor->lighting.position.w = 1;
        updateActorLights(actor);
        if (actor->lighting.flags & 0x20000)
            drawActorModel(&actor->lighting, 0x3002);
        else
            drawActorModel(&actor->lighting, 2);
    }
    updateEffectAction(actor);
    if (!(actor->flags & 0x100))
        actor->viewHeading = actor->lighting.rotation.y;
    copyVector(&actor->position, &actor->stagePosition);
    if (actor->flags & 64) {
        actor->position.x -= sine(actor->viewHeading) * actor->forwardOffset;
        actor->position.z -= cosine(actor->viewHeading) * actor->forwardOffset;
    }
    copyVector(&actor->rotation, &actor->lighting.rotation);
    actor->rotation.y = actor->viewHeading;
    if (!actor->playerIndex)
        updateStage(actor);
    if (missionFlags & 1) {
        actor->update = updateEventPlayer;
        actor->eventPhase = 0;
        setActorAction(actor, 0);
        playActorAnimation(actor, 0, 0);
        endAttack(actor);
        setAttachmentVisibility(&actor->lighting, 1, 0);
        actor->lighting.rotation.x = 0;
        if ((actor->cameraMode >= 36 && actor->cameraMode <= 42) || actor->cameraMode == 49)
            actor->cameraMode = 0;
        actor->partner = 0;
        actor->lockTarget = 0;
    }
    if (inLightVolume(&actor->position))
        actor->combatFlags |= 0x200;
    else
        actor->combatFlags &= ~0x200;
    saveCheckpoint();
}

void redrawStagePlayer(void *data)
{
    Actor *actor = (Actor *)data;
    if (onlineSessionActive() && jointPlayback && isSessionHost()) {
        if (!remotePlayback)
            return;
        if (actor->playerIndex == 1) {
            actor->recentButtons = playerInputFrames[playerReadIndex].recent;
            recentButtons[actor->playerIndex] = actor->recentButtons;
        } else {
            actor->recentButtons = remapButtons(recentStickButtons[actor->playerIndex], actor->playerIndex);
        }
        ++playerFrameSteps;
    }
    updateActorLights(actor);
    if (actor->lighting.flags & 0x20000)
        drawActorModel(&actor->lighting, 0x3002);
    else
        drawActorModel(&actor->lighting, 2);
    if (!actor->playerIndex)
        updateStage(actor);
}
