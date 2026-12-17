#include "actor_events.h"
#include "equipment.h"
#include "item_actions.h"
#include "item_use.h"

void standingPickup(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        setActorBehavior(actor, 5);
        playActorAnimation(actor, 50, actor->stateFlags & 2 ? 8 : 0);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= 28) {
            playActorSound(21, actor);
            collectWorldItem(actor, actor->interactionItem);
            if (actor->interactionItem->category == ItemCodeBase + 32)
                actor->statusFlags |= 0x80;
            else if (actor->interactionItem->category == ItemCodeBase + 47)
                actor->statusFlags |= 0x80;
            retireHeldItem(actor);
            ++actor->phase;
        }
    case 2:
        if (actor->flags & AnimationEnded) {
            actor->flags &= ~32;
            if (actor->buttons & LeftTrigger) {
                playActorAnimation(actor, 135, 4);
                setActorAction(actor, 16);
            } else {
                finishActorAction(actor, 45);
            }
        }
    }
}

void lowPickup(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->enemyDelay = 0;
        ++actor->phase;
        break;
    case 1:
        if (actor->enemyDelay++ >= 28) {
            playActorSound(21, actor);
            collectWorldItem(actor, actor->interactionItem);
            if (actor->interactionItem->category == ItemCodeBase + 32) {
                removeItemsByCode(ItemCodeBase + 32);
                actor->statusFlags |= 0x80;
            } else if (actor->interactionItem->category == ItemCodeBase + 47) {
                removeItemsByCode(ItemCodeBase + 47);
                actor->statusFlags |= 0x80;
            }
            retireHeldItem(actor);
            actor->enemyDelay = 0;
            ++actor->phase;
        }
        break;
    case 2:
        if (actor->enemyDelay++ >= 28)
            resumeLowStance(actor);
    }
}

void selectPickup(Actor *actor)
{
    if (actor->stateFlags & StateLowStance) {
        actor->updateAction = lowPickup;
        lowPickup(actor);
    } else {
        actor->updateAction = standingPickup;
        standingPickup(actor);
    }
}

void playerEatBait(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        actor->stateFlags = 0x40000;
        setActorBehavior(actor, 8);
        playActorAnimation(actor, 52, 0);
        actor->cameraMode = 0;
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= 60) {
            giveWorldItem(actor->interactionItem, actor, &actor->lighting);
            ++actor->phase;
        }
    case 2:
        if (actor->lighting.frame >= 218) {
            if (actor->interactionItem)
                retireHeldItem(actor);
            if (actor->category < 3000 || actor->category >= 5100) {
                if (randomBelow(3) == 1)
                    applyTimedEffect(actor, 4, 0, 1, actor->baitOwner);
                else
                    applyTimedEffect(actor, 17, 0, 1, actor->baitOwner);
            }
            actor->ateBait = 1;
            ++actor->phase;
        }
    case 3:
        if ((actor->flags & AnimationEnded) || (!isPlayerActor(actor) && (actor->buttons & ButtonB))) {
            actor->flags &= ~32;
            actor->stateFlags &= ~0x40000;
            finishActorAction(actor, 46);
        }
    }
}
