#include "revival.h"
#include "enemy.h"
#include "item_use.h"
#include "screen.h"
#include "timed_flash.h"

int actorDamageCategory(short category)
{
    if (category >= 100 && category < ItemCodeBase)
        return 1;
    if (category >= 1 && category <= 4)
        return 1;
    return 0;
}

void setAttachmentHighlight(ActorAttachment *item)
{
    item->lighting.highlighted = 1;
    if (item->secondary)
        item->secondary->lighting.highlighted = 1;
}

void resetActionState(Actor *actor)
{
    actor->flags &= 0x7d97d20f;
    actor->combatFlags &= ~64;
    if (!(playerCameraFlags(actor->playerIndex) & LockView))
        actor->cameraMode = 0;
    else
        addPlayerCameraFlags(actor->playerIndex, ManualLook);
    actor->preAction = actor->postAction = idleActor;
    actor->lighting.motionFlags &= ~1;
    actor->lighting.rotation.x = 0.0f;
    actor->stateFlags &= ~0x300;
    actor->bodyType = 2;
    endAttack(actor);
    endGuard(actor);
}

void useRevival(Actor *actor)
{
    ActorRevival *search = &actor->revival;
    int nearAttacker = 0;
    switch (actor->phase) {
    case 0:
        copyVector(&actor->position, &actor->stagePosition);
        if (actorDamageCategory(actor->damageCategory) && actor->damageSource &&
            actor->damageSource != actor && !pickupRestriction(((Actor *)actor->damageSource)->type->character))
            nearAttacker = 1;
        if (nearAttacker) {
            copyVector(&search->center, &actor->damageSource->position);
            search->center.y = actor->stagePosition.y;
            search->heading = actor->damageSource->rotation.y;
            search->useRing = 0;
        } else {
            copyVector(&search->center, &actor->stagePosition);
            search->heading = actor->lighting.rotation.y;
            search->useRing = 1;
        }
        actor->interactionItem = spawnItem(actor, 22, 0);
        actor->stateFlags &= ~StateConcealed;
        actor->lighting.renderFlags |= 0x400;
        actor->update = updateRevivingPlayer;
        actor->alternate = redrawRevivingPlayer;
        ++actor->phase;
    case 1:
        if (actor->interactionItem->flags & ItemConsumed) {
            actor->stateFlags = StateConcealed;
            actor->lighting.renderFlags |= 0x80000000;
            actor->lighting.renderFlags |= 0x200;
            ++actor->phase;
            actor->phaseFrame = 0;
            search->delay = (gameFlags & Timing50Hz ? 50 : 60) * 3;
        }
        break;
    case 2:
        if (search->delay-- < 0)
            actor->phase = search->useRing ? 4 : 3;
        break;
    case 3:
        if (searchNearAttacker(actor))
            actor->phase = 5;
        break;
    case 4:
        if (searchRevivalRing(actor))
            actor->phase = 5;
        break;
    case 5:
        actor->phase = 6;
    case 6:
        startTimedFlash(0, 10);
        actor->stateFlags &= ~StateConcealed;
        reattachActor(actor);
        actor->previousHealth = healthAfterChange[actor->playerIndex];
        healthAfterChange[actor->playerIndex] = 100.0f;
        actor->health = healthAfterChange[actor->playerIndex];
        healthBeforeChange[actor->playerIndex] = healthAfterChange[actor->playerIndex];
        actor->update = updateStagePlayer;
        actor->alternate = redrawStagePlayer;
        actor->lighting.renderFlags &= ~0x80000000;
        setAttachmentHighlight(actor->attachment);
        actor->lighting.renderFlags &= ~0x600;
        actor->lighting.flags &= ~0x80;
        copyVector(&actor->lighting.position, &search->destination);
        copyVector(&actor->stagePosition, &search->destination);
        resetActionState(actor);
        playActorAnimation(actor, 70, 0);
        actor->lighting.rotation.y = headingFromOffset(search->center.x - search->destination.x,
                                                       search->center.z - search->destination.z);
        actor->interactionItem->flags |= ItemTriggered;
        actor->interactionItem = 0;
        actor->alertState = 0;
        actor->cameraMode = 10;
        ++actor->phase;
        break;
    case 7:
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, 59);
    }
}

int tryRevival(Actor *actor)
{
    if (isPlayerActor(actor) && !(actor->combatFlags & 0x10000000) &&
        takeItem(ItemCodeBase + 22, &actor->bag)) {
        setActorAction(actor, 78);
        return 1;
    }
    return 0;
}
