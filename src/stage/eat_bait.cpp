#include "actor_events.h"
#include "actor_movement.h"
#include "equipment.h"
#include "item_actions.h"
#include "item_use.h"
#include "linkage.h"

// Pickup and consumption frames for the two-animation and single-animation paths.
DATA_SECTION int baitFrames[4] = {50, 70, 50, 160};

void eatBaitAction(Actor *actor)
{
    int animation;
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        actor->flags &= ~64;
        actor->stateFlags = 0x40000;
        setActorBehavior(actor, 8);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        actor->cameraMode = 0;
        switch (actor->type->character) {
        case 48: case 51: case 65: case 110:
            animation = 52;
            actor->baitTiming = 2;
            break;
        default:
            animation = 51;
            actor->baitTiming = 0;
        }
        setActorAnchors(actor, 0);
        playActorAnimation(actor, animation, 0);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= baitFrames[actor->baitTiming]) {
            giveWorldItem(actor->interactionItem, actor, &actor->lighting);
            if (actor->baitTiming == 2) {
                playModelChannel(&actor->lighting, 1, 7, 1);
                playActorSound(0xc17, actor);
            }
            actor->phase = (actor->animation == 52) + 2;
        }
        break;
    case 2:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 52, 0);
            actor->phase = 3;
        }
        break;
    case 3:
        if (actor->lighting.frame >= baitFrames[actor->baitTiming + 1]) {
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
    case 4:
        if (actor->flags & AnimationEnded) {
            actor->flags &= ~32;
            actor->stateFlags &= ~0x40000;
            releaseActorAnchors(actor);
            finishActorAction(actor, 46);
            return;
        }
    }
    if (actor->buttons & ButtonB) {
        releaseActorAnchors(actor);
        setActorAction(actor, 0);
        actor->stateFlags &= ~0x40000;
    }
}

void alignActorToBody(Actor *actor)
{
    Vec4 delta;
    subtractPosition(&delta, &actor->position, &actor->stagePosition);
    addPosition(&actor->lighting.origin, &delta);
    addPosition(&actor->lighting.position, &delta);
    addPosition(&actor->stagePosition, &delta);
}
