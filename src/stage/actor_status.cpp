#include "sinm.h"
#include "character.h"
#include "linkage.h"
#include "results.h"
#include "screen.h"
#include "stage.h"

DATA_SECTION unsigned short actorSerial = 0;
DATA_SECTION unsigned short playerStatus[2] = {};
DATA_SECTION short eventBlockers = 0;
DATA_SECTION unsigned controlLocks = 0;
DATA_SECTION Actor *defeatSource = 0;
DATA_SECTION signed char stageEventIndex = 0;

enum { RevivalItem = ItemCodeBase + 22 };

int actorEffectLevel(Actor *actor)
{
    if (actor->stateFlags & StateWallCamouflage)
        return 3;
    if ((actor->stateFlags & StateConcealed) || (actor->stateFlags & StateDisguise))
        return 2;
    if (actor->statusFlags & StatusCamouflaged)
        return 2;
    if (actor->statusFlags & StatusDisguised)
        return 1;
    return 0;
}

void assignActorSerial(CollisionBody *actor)
{
    ++actorSerial;
    if (actorSerial >= 50000)
        actorSerial = 0;
    actor->serial = actorSerial;
}

unsigned char actorEffect(Actor *actor)
{
    return actor->effectFlags & 3;
}

void clearActorEffect(Actor *actor)
{
    actor->effectFlags &= ~3;
    actor->effectSource = 0;
    actor->effectTimer = 0;
    if (isPlayerActor(actor))
        playerStatus[actor->playerIndex] &= ~1;
}

int updateActorTimers(Actor *actor)
{
    if (actorEffect(actor)) {
        if (isPlayerActor(actor))
            playerStatus[actor->playerIndex] |= 1;
        if (actor->effectTimer-- < 0)
            clearActorEffect(actor);
        if (actor->effectDelay > 0 && !(actor->stateFlags & 0x2000))
            --actor->effectDelay;
    }
    if (actor->statusFlags & 4) {
        if (--actor->strengthTime < 0)
            actor->statusFlags &= ~4;
    }
    if (actor->statusFlags & 2) {
        if (actor->health > 1.0f) {
            actor->statusFlags &= ~2;
            ((PowerAura *)actor->goldAura)->life = 0;
            actor->goldTime = 0;
        }
    }
    if (actor->statusFlags & StatusDisguised) {
        switch (actor->appearanceTimer) {
        case 0:
            spawnChangeEffect(&actor->lighting.position, (gameFlags & Timing50Hz) ? 75 : 90);
            actor->lighting.flags |= 0x1000;
        // Fall through to decrement the timer before restoring the model.
        default:
            --actor->appearanceTimer;
            break;
        case -1:
            setActorAppearance(&actor->lighting, actor->type->appearance);
            --actor->appearanceTimer;
            actor->statusFlags &= ~StatusDisguised;
            break;
        }
    }
    if (actor->statusFlags & StatusCamouflaged) {
        if (--actor->fadeTimer < 0) {
            actor->lighting.flags &= ~0x20000;
            spawnChangeEffect(&actor->lighting.position, (gameFlags & Timing50Hz) ? 75 : 90);
            actor->statusFlags &= ~StatusCamouflaged;
        } else {
            actor->lighting.flags |= 0x20000;
        }
    }
    if (actor->enrageTime > 0)
        --actor->enrageTime;
    if (actor->grabGrace > 0)
        --actor->grabGrace;
    if (actor->damageGrace > 0)
        --actor->damageGrace;
    return 0;
}

int isPlayerActor(Actor *actor)
{
    return actor->playerIndex <= 1;
}

int stage9Phase()
{
    if (missionStats[0].character == Rikimaru && currentStage == 9)
        return stageEventIndex;
    return 0;
}

int actorBusy(Actor *actor)
{
    if (!actor)
        return 2;
    if (actor->stateFlags & 0x8c4896d4)
        return 1;
    if (actor->partner)
        return 1;
    return 0;
}

int eventEligibility(Actor *actor)
{
    if (!actor)
        return 0;
    if (eventBlockers)
        return 7;
    if (actor->stateFlags & 0x80040)
        return 5;
    switch (actor->action) {
    case 78:
        return 4;
    case 38: case 39: case 40: case 41: case 42:
    case 43: case 44: case 45: case 46: case 47:
    case 52: case 53: case 57:
        return 5;
    case 21:
        return 6;
    }
    if (actorPauses())
        return 8;
    if (actor->health < 1.0f) {
        if (!(actor->combatFlags & 0x10000000) && carriedCount(RevivalItem, &actor->bag))
            return 4;
        return 2;
    }
    return 1;
}

int beginActorEvent(Actor *actor)
{
    if (eventEligibility(actor) == 1) {
        actor->flags |= ActorInEvent;
        clearActorEffect(actor);
        controlLocks |= 9;
        return 1;
    }
    return 0;
}

void blockActorEvents()
{
    ++eventBlockers;
}

void allowActorEvents()
{
    --eventBlockers;
}

int actorFacing(Actor *actor)
{
    int facing = 5;
    if (actor) {
        if (actor->rotation.y > -0.7853982f && actor->rotation.y < 0.7853982f)
            facing = 0;
        else if (actor->rotation.y >= 0.7853982f && actor->rotation.y < 2.3561945f)
            facing = 1;
        else if (actor->rotation.y <= -0.7853982f && actor->rotation.y > -2.3561945f)
            facing = 3;
        else
            facing = 2;
    }
    return facing;
}

int inStage9FinalPhase(Actor *actor)
{
    if (isPlayerActor(actor))
        return stage9Phase() == 4;
    return 0;
}

void clearActorStatusBit0(Actor *actor)
{
    actor->statusFlags &= ~1;
}

int defeatState(Actor *actor)
{
    if (!actor)
        return 0;
    if (actor->combatFlags & 0x10000000)
        return 2;
    if ((actor->stateFlags & 0x8000) && !carriedCount(RevivalItem, &actor->bag)) {
        switch (actor->action) {
        case 78:
            break;
        case 80:
            defeatSource = 0;
            return 3;
        default:
            defeatSource = actor->lastAttacker == actor ? 0 : actor->lastAttacker;
            return 2;
        }
    }
    return 1;
}

void requestActorAction(Actor *actor, short flags)
{
    if (actor)
        actor->requests |= flags;
}

unsigned actorState(Actor *actor)
{
    return actor->stateFlags;
}
