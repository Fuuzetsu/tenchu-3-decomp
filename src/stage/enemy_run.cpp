#include "enemy.h"
#include "model_draw.h"
#include "screen.h"
#include "skill_demo.h"

void runEnemy(void *task)
{
    Actor *actor = (Actor *)task;
    Actor *target = 0, *other = 0;
    int change = 0;
    if (demoFlags & 1)
        return;
    if (enemyShutdown) {
        removeEnemy(actor);
        return;
    }
    if (actor->removeRequested) {
        if (removeEnemy(actor))
            return;
    }
    if (playerActors[0]) {
        target = playerActors[0];
        actor->playerDistance[0] = distanceXYZ(&actor->position, &target->position);
    } else {
        actor->playerDistance[0] = 10000000.0f;
    }
    if (gameFlags & SplitScreen) {
        if (playerActors[1]) {
            other = playerActors[1];
            actor->playerDistance[1] = distanceXYZ(&actor->position, &other->position);
        } else {
            actor->playerDistance[1] = 10000000.0f;
        }
    } else {
        actor->playerDistance[1] = actor->playerDistance[0];
    }
    updateActorLights(actor);
    if (!updateEnemyArea(actor))
        return;
    if (demoFlags & 1)
        return;

    rechargeActor(actor);
    updateButtonB(actor);
    clearMovement(actor);
    updateActorTimers(actor);
    copyVector(&actor->previousPosition, &actor->stagePosition);
    rememberEnemyTarget(actor);
    change = checkStageResponse(actor);
    if (!change) {
        change = checkActorDamage(actor);
        if (!change) {
            change = checkActorEffect(actor);
            if (!change)
                change = checkActorItem(actor);
        } else {
            stageActors.hitFlags |= actor->hitFlags;
            if (actor->alertState & 2) {
                actor->behaviorTimer = 0;
            } else if (!(actor->alertState & 8)) {
                actor->alertState = 2;
                actor->behaviorTimer = 0;
                actor->behaviorPhase = 0;
            }
        }
    }
    if (actor->lighting.modelId == 71 && change) {
        stageActors.enemy71Timer = 0;
        actor->removeRequested = 1;
        spawnChangeEffect(&actor->position, 30);
        return;
    }
    if (change || inEffectAction(actor) || actor->action == 87 || actor->action == 53) {
        if (!(change & 8)) {
            if (enemyExitActions[actor->type->character])
                enemyExitActions[actor->type->character](actor);
        }
    }

    if (!(missionFlags & 1)) {
        actor->inputHistory.unknown04 = 0;
        actor->queuedInput = 0;
        actor->buttons = 0;
        if (enemyMode > 1) {
            actor->buttons = heldButtons[1];
            actor->recentButtons = recentButtons[1];
            actor->pressedButtons = pressedButtons[1];
            readActorInput(actor, 1);
        } else if (enemyInRange(actor, 3500.0f, 1)) {
            if (!(stageActors.playerLockFlags & 1)) {
                actor->behavior(actor);
                if (!change && !inEffectAction(actor) && !(change & 8))
                    checkEnemyNoise(actor);
            }
            if (controlLocks & 4) {
                actor->inputHistory.unknown04 = 0;
                actor->queuedInput = 0;
                actor->behaviorInput = 0;
                actor->buttons = 0;
            }
            actor->recentButtons = actor->buttons;
            actor->pressedButtons = actor->buttons;
            if (!change)
                applyEnemyInput(actor);
        }
        actor->preAction(actor);
        actor->updateAction(actor);
        actor->postAction(actor);
        updateActorAnimation(actor);
    }

    updateActorPosition(actor);
    if (!(actor->stateFlags & 0x8000)) {
        if (actor->combatFlags & Hovering) {
            if (actor->stateFlags & 0x80) {
                actor->hoverOffset -= 1.97f;
                if (actor->hoverOffset < 1.0f)
                    actor->hoverOffset = 0.0f;
            }
            actor->movement.y = (actor->unknown520[0] - actor->position.y - actor->hoverOffset)
                              * 0.08f + actor->movement.y;
        }
        playEnemyAmbient(actor);
        actor->combatFlags &= ~0x3101000;
        if (enemyInRange(actor, 1000.0f, 0))
            resolveActorContacts(actor);
        updateFallingActor(actor);
        if (actor->flags & 0x800) {
            actor->stateFlags |= 1;
            addPosition(&actor->lighting.position, &actor->movement);
            addPosition(&actor->stagePosition, &actor->movement);
        } else {
            actor->stateFlags &= ~1;
            if (enemyInRange(actor, 3500.0f, 1))
                moveOnTerrain(actor);
        }
    } else {
        if (deathSlotActive(actor))
            moveOnTerrain(actor);
        else if (actor->action == 101)
            moveOnTerrain(actor);
    }

    if (actor->alertState != 16) {
        if (!(missionFlags & 1)) {
            if (actor->unknown530 > 0)
                --actor->unknown530;
            if (!((actor->actorIndex + renderFrame) & 15)) {
                selectEnemyTarget(actor);
                if (canSeeActor(&actor->targetDistance, actor, actor->enemyTarget, actor->combatFlags & TargetVisible))
                    actor->combatFlags |= TargetVisible;
                else
                    actor->combatFlags &= ~TargetVisible;
            }
        } else {
            actor->combatFlags &= ~TargetVisible;
        }
        if (actor->combatFlags & TrackTarget)
            aimAtTarget(actor, &actor->enemyTarget->position);
    }
#include "enemy_attachment.inl"
    if (!(actor->combatFlags & TargetVisible) && (actor->alertState & 8))
        ++actor->lostTargetFrames;
    if (missionFlags & 1)
        setAttachmentVisibility(&actor->lighting, 0, 0);
    else
        drawActorModel(&actor->lighting, 3);
    updateEffectAction(actor);
    if (!(actor->flags & 0x100))
        actor->viewHeading = actor->lighting.rotation.y;
    setBodyTransform(actor, &actor->stagePosition, &actor->lighting.rotation);
}
