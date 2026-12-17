#include "enemy.h"
#include "screen.h"

int checkActorItem(Actor *actor)
{
    int result = 0;
    result = checkItemContact(actor);
    return result;
}

int clearMovement(Actor *actor)
{
    zeroVector(&actor->movement);
    return 0;
}

void rechargeActor(Actor *actor)
{
    if (actor->action != 29) {
        actor->impactDuration += 1;
        if (actor->impactDuration > actor->type->impactDuration * 8)
            actor->impactDuration = actor->type->impactDuration * 8;
    }
    if (!(actor->stateFlags & 0x1000)) {
        actor->guardTime += 1;
        if (actor->guardTime > actor->type->guardDuration * 8)
            actor->guardTime = actor->type->guardDuration * 8;
    }
    if (!(actor->stateFlags & StateOnCeiling)) {
        if (actor->ceilingStamina < 6000)
            actor->ceilingStamina += (gameFlags & Timing50Hz ? 6 : 5) * 6;
    }
}

void updateButtonB(Actor *actor)
{
    if (actor->buttonBDelay <= 0) {
        if (actor->pressedButtons & ButtonB) {
            actor->buttonBWindow = gameFlags & Timing50Hz ? 5 : 6;
            actor->buttonBDelay = actor->buttonBWindow + (gameFlags & Timing50Hz ? 16 : 20);
        }
    } else {
        if (actor->pressedButtons & ButtonB) {
            actor->buttonBDelay = (gameFlags & Timing50Hz ? 5 : 6) + (gameFlags & Timing50Hz ? 16 : 20);
        } else {
            --actor->buttonBDelay;
        }
        if (actor->buttonBWindow > 0)
            --actor->buttonBWindow;
    }
}

int inEffectAction(Actor *actor)
{
    if (actor->action != 76 && actor->action != 77)
        return 0;
    return 1;
}

void setActorTimer(Actor *actor, short frames)
{
    actor->grabGrace = frames;
}

void updateEffectAction(Actor *actor)
{
    switch (actor->effectPhase) {
    default:
        if (actor->stateFlags & 0x100) {
            setActorTimer(actor, gameFlags & Timing50Hz ? 16 : 20);
            ++actor->effectPhase;
        }
        break;
    case 1:
        if (!(actor->stateFlags & 0x100))
            actor->effectPhase = 0;
    }
}

// Dispatch just the lowest recognized bit. The queued mask may
// combine several actions or contain bits handled elsewhere.
int applyEnemyInput(Actor *actor)
{
    int i;
    unsigned bit;
    if ((actor->flags & 32) || (actor->stateFlags & 0x200))
        return 0;
    bit = 1;
    for (i = 0; i < 32; ++i) {
        switch (actor->queuedInput & bit) {
        case 0x00000001: setActorAction(actor, 57); return 1;
        case 0x00000002: setActorAction(actor, 58); return 1;
        case 0x00000004: setActorAction(actor, 59); return 1;
        case 0x00000100: setActorAction(actor, 35); return 1;
        case 0x00000200: setActorAction(actor, 36); return 1;
        case 0x00010000: setActorAction(actor, 19); return 1;
        case 0x00020000: setActorAction(actor, 20); return 1;
        case 0x00040000: setActorAction(actor, 21); return 1;
        case 0x00080000: setActorAction(actor, 22); return 1;
        case 0x00100000: setActorAction(actor, 32); return 1;
        case 0x01000000: setActorAction(actor, 64); return 1;
        case 0x02000000: setActorAction(actor, 66); return 1;
        case 0x04000000: setActorAction(actor, 67); return 1;
        case 0x08000000: setActorAction(actor, 65); return 1;
        case 0x80000000: setActorAction(actor, 94); return 1;
        }
        bit <<= 1;
    }
    return 0;
}

void setDamageGrace(Actor *actor, short frames)
{
    actor->damageGrace = frames;
}

void resetGrabGrace(Actor *actor, short frames)
{
    actor->grabGrace = frames;
    actor->effectPhase = 0;
}
