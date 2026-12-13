#include "item_use.h"
#include "ledge.h"

void beginLedgeAlignment(Actor *actor)
{
    LedgeGrab *grab = &actor->ledge;
    copyXYZ(&actor->lighting.position, &grab->position);
    if (actor->flags & 0x40) {
        actor->lighting.position.x += sine(actor->lighting.rotation.y) * actor->offsetGoal;
        actor->lighting.position.z += cosine(actor->lighting.rotation.y) * actor->offsetGoal;
    }
    grab->turnTotal = turnHeading(grab->heading, -actor->lighting.rotation.y);
    grab->turned = 0;
    grab->turnStep = grab->turnTotal / 6;
}

void alignWithLedge(Actor *actor)
{
    LedgeGrab *grab = &actor->ledge;
    subtractVector(&actor->movement, &grab->position, &actor->lighting.position);
    if (0.0f > grab->turnTotal) {
        if (grab->turnTotal >= grab->turned) {
            actor->lighting.rotation.y = grab->heading;
            actor->ledge.aligned = 1;
            return;
        }
    } else {
        if (grab->turned >= grab->turnTotal) {
            actor->lighting.rotation.y = grab->heading;
            actor->ledge.aligned = 1;
            return;
        }
    }
    actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, grab->turnStep);
    grab->turned += grab->turnStep;
}

void dropLedgeAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        startForwardOffset(actor, 0, -2);
        actor->offsetGoal = 0;
        actor->offsetStep = -2;
        actor->preAction = reverseForwardOffset;
        actor->lighting.position.y += 180;
        actor->flags |= 0x80;
        actor->flags &= ~0x2000000;
        actor->fallState = 0;
        actor->lighting.rotation.x = 0;
        actor->ledge.dropPhase = 0;
        actor->ledge.dropTime = 0;
        break;
    case 1:
        switch (actor->ledge.dropPhase) {
        case 0:
            if (actor->ledge.dropTime++ > 3) {
                actor->flags &= ~0x80;
                ++actor->ledge.dropPhase;
            }
        }
    }
    actor->type->actions[28](actor);
}
