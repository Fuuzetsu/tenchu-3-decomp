#include "clear_conditions.h"
#include "item_manager.h"
#include "mission_event.h"
#include "player_frame.h"
#include "results.h"
#include "screen.h"
#include "stage.h"
#include "stage_transition.h"

int clearPlayerAlive()
{
    if (!playerActors[0])
        return 0;
    if (playerActors[0]->health < 1.0f)
        return 0;
    return 1;
}

Actor *findClearActor(int model)
{
    Actor *actor = 0;
    int i = 0;
    do {
        actor = stageActors.actors[i];
        if (actor && actor->lighting.modelId == model) {
            actor->alertState = 8;
            return actor;
        }
        ++i;
    } while (i < stageActors.count);
    return 0;
}

int enterClearEvent(Actor *actor)
{
    if (eventRequests & 2) {
        setActorAction(actor, 0);
        actor->update = updateEventPlayer;
        actor->eventPhase = 0;
        removeItemsByModel(actor->type->appearance);
        missionFlags &= ~2;
        return 1;
    }
    return 0;
}

enum { TargetDefeated = 0x8000 };

// Wait for the mission to expose its target. Some layouts wait for the
// defeat state, which can lag the frame where health ran out.
#define WAIT_FOR_TARGET(model)               \
    case 0:                                  \
        if (!(missionFlags & 2))             \
            break;                           \
        event->actor = findClearActor(model); \
        if (event->actor)                    \
            ++event->phase;                  \
        break

#define CLEAR_ON_DEFEAT(name, model, waiting)       \
    void name(ClearEvent *event)                    \
    {                                               \
        Actor *player = 0, *other = 0;              \
        if (!clearPlayerAlive())                    \
            return;                                 \
        player = playerActors[0];                   \
        switch (event->phase) {                     \
        WAIT_FOR_TARGET(model);                     \
        case 1:                                     \
            if (waiting)                            \
                break;                              \
            stageEventFlags |= 1;                   \
            if (enterClearEvent(event->actor))      \
                ++event->phase;                     \
        }                                           \
    }

CLEAR_ON_DEFEAT(clearStage8Layout1, 15, !(event->actor->health < 1.0f))
CLEAR_ON_DEFEAT(clearStage8Layout0, 17, !(event->actor->health < 1.0f))
CLEAR_ON_DEFEAT(clearStage4Layout1, 21, !(event->actor->health < 1.0f))
CLEAR_ON_DEFEAT(clearStage6Layout2, 18, !(event->actor->stateFlags & TargetDefeated))
CLEAR_ON_DEFEAT(clearStage2Layout2, 3, event->actor->health >= event->actor->maxHealth * 0.4)

void clearStage6Layout1(ClearEvent *event)
{
    Actor *player = 0, *other = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    WAIT_FOR_TARGET(18);
    case 1:
        if (event->actor->flags & ActorReady)
            ++event->phase;
        break;
    case 2:
        if (!(event->actor->health < 1.0f))
            break;
        stageEventFlags |= 1;
        if (enterClearEvent(event->actor))
            ++event->phase;
    }
}

void clearStage7Layout0(ClearEvent *event)
{
    Actor *player = 0, *other = 0;
    if (!playerActors[0])
        return;
    if (playerActors[0]->health < 1.0f)
        return;
    switch (event->phase) {
    WAIT_FOR_TARGET(19);
    case 1:
        if (!(event->actor->stateFlags & TargetDefeated))
            break;
        stageEventFlags |= 2;
        missionFlags &= ~2;
        ++event->phase;
        break;
    case 2:
        if (enterClearEvent(event->actor))
            ++event->phase;
    }
}

void clearStage17(ClearEvent *event)
{
    Actor *player = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    WAIT_FOR_TARGET(31);
    case 1:
        if (!(event->actor->stateFlags & TargetDefeated))
            break;
        stageEventFlags |= 1;
        ++event->phase;
        break;
    case 2:
        if (enterClearEvent(event->actor))
            ++event->phase;
    }
}

void clearStage5Layout1(ClearEvent *event)
{
    Actor *player = 0, *other = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    WAIT_FOR_TARGET(27);
    case 1:
        if (!(event->actor->stateFlags & TargetDefeated))
            break;
        recordMissionTime(playerActors[0]->playerIndex);
        requestActorAction(player, 2);
        ++event->phase;
    }
}

void clearStage2Layout1(ClearEvent *event)
{
    Actor *player = playerActors[0], *other = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    WAIT_FOR_TARGET(25);
    case 1:
        if (event->actor->stateFlags & TargetDefeated) {
            event->firstCount = gameFlags & Timing50Hz ? 50 : 60;
            recordMissionTime(player->playerIndex);
            requestActorAction(player, 2);
            ++event->phase;
        }
    }
}

void clearStage1Layout1(ClearEvent *event)
{
    Actor *player = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    WAIT_FOR_TARGET(30);
    case 1:
        if (event->actor->stateFlags & TargetDefeated) {
            event->firstCount = gameFlags & Timing50Hz ? 50 : 60;
            recordMissionTime(player->playerIndex);
            ++event->phase;
        }
        break;
    case 2:
        if (--event->firstCount < 0)
            player->requests |= 2;
    }
}

void clearStage1Layout0(ClearEvent *event)
{
    Actor *player = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    WAIT_FOR_TARGET(7);
    case 1:
        if (event->actor->stateFlags & TargetDefeated) {
            event->firstCount = gameFlags & Timing50Hz ? 50 : 60;
            recordMissionTime(player->playerIndex);
            ++event->phase;
        }
        break;
    case 2:
        stageEventFlags |= 64;
    }
}

// This layout has a registered callback but no phase handlers.
void clearStage3Layout2(ClearEvent *event)
{
    Actor *player = 0, *other = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    int state = event->phase;
}

#define INSIDE_CLEAR_ZONE(player, zone)                                            \
    ((player)->position.x > (zone)->minX && (player)->position.x < (zone)->maxX && \
     (player)->position.z > (zone)->minZ && (player)->position.z < (zone)->maxZ && \
     (player)->position.y > (zone)->minY && (player)->position.y < (zone)->maxY)

void clearStage5Layout2(ClearEvent *event)
{
    Actor *player = 0, *other = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    case 0:
        if (INSIDE_CLEAR_ZONE(player, event->zone))
            ++event->phase;
        break;
    case 1:
        recordMissionTime(playerActors[0]->playerIndex);
        requestActorAction(player, 2);
        ++event->phase;
    }
}

void clearStage4Layout2(ClearEvent *event)
{
    Actor *player = 0, *other = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    case 0:
        if (INSIDE_CLEAR_ZONE(player, event->zone)) {
            if (!carriedCount(10049, &player->bag))
                break;
            ++event->phase;
        }
        break;
    case 1:
        recordMissionTime(playerActors[0]->playerIndex);
        requestActorAction(player, event->zone->action);
        ++event->phase;
    }
}
