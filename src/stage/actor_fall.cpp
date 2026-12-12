#include "actor_events.h"
#include "enemy.h"
#include "linkage.h"
#include "player_camera.h"
#include "screen.h"

DATA_SECTION int (*stageFallZone)(const Vec4 *position, int layer) = 0;
DATA_SECTION unsigned (*stageActorResponse)(Actor *actor, Vec4 *position, float *heading) = 0;

int inFallZone(const Vec4 *position, int layer)
{
    if (stageFallZone)
        return stageFallZone(position, layer);
    return 0;
}

unsigned actorStageEvent(Actor *actor, Vec4 *position, float *heading)
{
    if (stageActorResponse)
        return stageActorResponse(actor, position, heading);
    return 0;
}

int checkStageResponse(Actor *actor)
{
    float facing;
    unsigned response;
    Vec4 position;
    if (actor->action == 80)
        return 1;
    if (actor->stageResponse == 1)
        return 1;
    actor->areaLayer = enemyAreaLayer(&actor->stagePosition, actor->areaLayer);
    response = actorStageEvent(actor, &position, &facing);
    if (response & 0x80000000) {
        moveActor(actor, &position);
        actor->lighting.rotation.y = facing;
    }
    actor->stageResponse = (unsigned char)(response & 0x7fffffff);
    switch (actor->stageResponse) {
    case 0:
        if (!inFallZone(&actor->stagePosition, actor->areaLayer))
            break;
    case 1:
        actor->stageResponse = 1;
        beginActorFall(actor);
        return 1;
    case 2:
        setActorAction(actor, 80);
        return 1;
    case 3:
        setActorAction(actor, 23);
        addPlayerCameraFlags(actor->playerIndex, 16);
        return 1;
    }
    return 0;
}

void beginActorFall(Actor *actor)
{
    actor->cameraMode = 43;
    actor->viewHeight = actor->stagePosition.y;
    detachActor(actor);
}

void displayActorHealth(Actor *actor, Actor *source, int extended, unsigned flags)
{
    int side = 2;
    if (actor) {
        if (source) {
            if (source == actor)
                return;
            if (source == playerActors[0])
                side = 0;
            else if (source == playerActors[1])
                side = 1;
        }
        if (actorEffect(actor))
            flags |= 0x21;
        queueHealthDisplay(side, actor, extended, flags);
    }
}

void clearAttachmentHighlight(ActorAttachment *attachment)
{
    attachment->lighting.highlighted = 0;
    if (attachment->children[1])
        attachment->children[1]->lighting.highlighted = 0;
}

void createDeathAura(ModelLighting *model);

int updateFallingActor(Actor *actor)
{
    if (actor->stageResponse == 1) {
        actor->cameraMode = 43;
        actor->flags |= 0x2002880;
        actor->stateFlags = 0x280;
        actor->movement.z = 0.0f;
        actor->movement.x = 0.0f;
        // Fall distance is measured from the point of detachment.
        if (actor->stagePosition.y - actor->viewHeight > 800.0f) {
            if (actor->lighting.modelId != 15)
                setAttachmentVisibility(&actor->lighting, 1, 0);
            actor->combatFlags |= ForceInactiveArea;
            if (actor->health >= 1.0f) {
                actor->shotSubject = actor;
                actor->lastAttacker = actor;
                actor->shotTarget = actor;
            }
            if (actor->health >= 1.0f)
                playActorVoice(actor, 12);
            actor->previousHealth = actor->health;
            actor->health = 0.0f;
            if (isPlayerActor(actor)) {
                healthBeforeChange[actor->playerIndex] = healthAfterChange[actor->playerIndex];
                healthAfterChange[actor->playerIndex] = 0.0f;
            } else {
                displayActorHealth(actor, 0, 1, actorEffect(actor) ? 1 : 0);
            }
            actor->alertState = 16;
            actor->targetDistance = 10000000.0f;
            actor->lighting.flags |= 0x80;
            clearAttachmentHighlight(actor->attachment);
            actor->stateFlags = 0x8200;
            if (!isPlayerActor(actor)) {
                if (!(actor->changeFlags & 4)) {
                    --stageActors.activeEnemies;
                    ++stageActors.defeatedEnemies;
                }
                if (actor->lighting.modelId == 44) {
                    actor->previousHealth = 0.0f;
                    createDeathAura(&actor->lighting);
                    actor->removeRequested = 1;
                    ++actor->phase;
                }
            }
            requestActorAction(actor, gameFlags & SplitScreen ? 4 : 1);
        }
        return 1;
    }
    return 0;
}
