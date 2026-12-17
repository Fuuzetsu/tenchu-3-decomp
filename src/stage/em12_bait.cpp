#include "actor_events.h"
#include "actor_movement.h"
#include "equipment.h"
#include "item_actions.h"
#include "item_use.h"
#include "linkage.h"

#include "em12_actions.h"

DATA_SECTION int em12BaitFrames[4] = {20, 214, 95, 175};

void em12EatBait(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        actor->flags &= ~64;
        actor->stateFlags = 0x40000;
        setActorBehavior(actor, 8);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 52, 0);
        actor->cameraMode = 0;
        if (actor->type->character == 79)
            actor->baitTiming = 2;
        else
            actor->baitTiming = 0;
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= em12BaitFrames[actor->baitTiming]) {
            giveWorldItem(actor->interactionItem, actor, &actor->lighting);
            if (actor->baitTiming == 2) {
                playModelChannel(&actor->lighting, 1, 7, 1);
                playActorSound(0xc17, actor);
            }
            ++actor->phase;
        }
    case 2:
        if (actor->lighting.frame >= em12BaitFrames[actor->baitTiming + 1]) {
            if (actor->interactionItem)
                retireHeldItem(actor);
            if (randomBelow(3) == 1)
                applyTimedEffect(actor, 4, 0, 1, actor->baitOwner);
            else
                applyTimedEffect(actor, 15, 0, 1, actor->baitOwner);
            actor->ateBait = 1;
            ++actor->phase;
            playModelChannel(&actor->lighting, 1, 2, 1);
        }
    case 3:
        if (actor->buttons & ButtonB) {
            releaseActorAnchors(actor);
            setActorAction(actor, 0);
            actor->stateFlags &= ~0x40000;
            break;
        }
    case 4:
        if (actor->flags & AnimationEnded) {
            actor->flags &= ~32;
            actor->stateFlags &= ~0x40000;
            releaseActorAnchors(actor);
            finishActorAction(actor, 46);
        }
    }
}
