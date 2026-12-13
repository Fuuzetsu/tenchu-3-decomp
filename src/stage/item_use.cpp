#include "item_use.h"
#include "character.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent hookEvents[] = {
    {12, FrameEffect, 1, 3}, {20, FrameEffect, 1, 2}, {20, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent grappleEvents[] = {
    {7, FrameEffect, 1, 3}, {7, FrameEffect, 1, 2}, {7, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

void retireHeldItem(Actor *actor)
{
    if (actor->interactionItem) {
        retireWorldItem(actor->interactionItem);
        actor->interactionItem = 0;
    }
}

void refundHeldItem(Actor *actor, int code)
{
    restoreItem(code, &actor->bag);
}

int hasActorAction(Actor *actor, int action)
{
    return actor->type->actions[action] != standByAction;
}

int tryQueuedAttack58(Actor *actor)
{
    switch (actor->type->character) {
    case Rikimaru:
        if (actor->attachment->id != 5 && hasActorAction(actor, 58) && (actor->queuedInput & 3)) {
            setActorAction(actor, 58);
            return 1;
        }
        break;
    case Tesshu:
        if (!(activeSkills[actor->playerIndex] & UpperStraightCombo))
            break;
        // Fall through when the combo has been learned.
    default:
        if (hasActorAction(actor, 58) && (actor->queuedInput & 3)) {
            setActorAction(actor, 58);
            return 1;
        }
    }
    return 0;
}

int tryQueuedAttack59(Actor *actor)
{
    if (hasActorAction(actor, 59) && (actor->queuedInput & 4)) {
        setActorAction(actor, 59);
        return 1;
    }
    return 0;
}
