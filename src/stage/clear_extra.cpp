#include "clear_conditions.h"
#include "fade.h"
#include "results.h"
#include "save.h"
#include "screen.h"
#include "stage.h"
#include "stage_transition.h"

// Each layout reserves a different run of slots before the final fight.
#define REMOVE_EXTRA_ENEMIES(start, slots)                                    \
    i = 0;                                                                    \
    do {                                                                      \
        actor = stageActors.actors[(start) + i];                              \
        if (!actor)                                                           \
            continue;                                                         \
        actor->removeRequested = 1;                                           \
    } while (++i < (slots));                                                  \
    stageActors.nearbyEnemies[0][0] = stageActors.nearbyEnemies[0][1] =        \
        stageActors.nearbyEnemies[0][2] = 0

#define EXTRA_BOSS(name, start, slots, model, waiting)                        \
    void name(ClearEvent *event)                                              \
    {                                                                         \
        Actor *player = 0, *actor = 0;                                        \
        int i;                                                                \
        if (!clearPlayerAlive())                                              \
            return;                                                           \
        player = playerActors[0];                                             \
        switch (event->phase) {                                               \
        case 0:                                                               \
            if (!(missionFlags & 2))                                          \
                break;                                                        \
            REMOVE_EXTRA_ENEMIES(start, slots);                               \
        case 1:                                                               \
            event->actor = findClearActor(model);                             \
            if (event->actor)                                                 \
                ++event->phase;                                               \
            break;                                                            \
        case 2:                                                               \
            if (event->actor->flags & ActorReady)                             \
                ++event->phase;                                               \
            break;                                                            \
        case 3:                                                               \
            if (waiting)                                                      \
                break;                                                        \
            stageEventFlags |= 1;                                             \
            if (enterClearEvent(event->actor))                                \
                ++event->phase;                                               \
        }                                                                     \
    }

EXTRA_BOSS(clearStage29Layout0, 2, 14, 102, !(event->actor->stateFlags & TargetDefeated))
EXTRA_BOSS(clearStage29Layout1, 4, 13, 102, event->actor->health >= event->actor->maxHealth / 3.0f)
EXTRA_BOSS(clearStage30Layout1, 5, 17, 20, event->actor->health >= event->actor->maxHealth / 3.0f)

int stage29DefeatPending()
{
    Actor *actor = 0, *attacker = 0;
    int i = 0;
    do {
        actor = stageActors.actors[3 + i];
        if (actor) {
            // As in stage 2, the logical negation comes before the mask.
            if ((int)!actor->flags & ActorReady)
                continue;
            if (actor->type->character == 111)
                continue;
            if (actor->health < 1.0f) {
                attacker = actor->lastAttacker;
                if (!attacker)
                    return 1;
                if ((attacker->category >= 1 && attacker->category <= 4) ||
                    attacker->category == 10001 || attacker->lighting.modelId == 71)
                    return 1;
            }
        }
    } while (++i < 14);
    return 0;
}

void clearStage29Layout2(ClearEvent *event)
{
    Actor *player = 0, *actor = 0;
    int i;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    case 0:
        if (stageEventIndex != 1) {
            if (stage29DefeatPending()) {
                requestActorAction(player, 1);
                if (gameSave.data.difficulty <= 0)
                    requestActorAction(player, 0x400);
                event->phase = 99;
            }
            break;
        }
        ++event->phase;
    case 1:
        if (!(missionFlags & 2))
            break;
        REMOVE_EXTRA_ENEMIES(3, 14);
    case 2:
        event->actor = findClearActor(103);
        if (event->actor)
            ++event->phase;
        break;
    case 3:
        if (event->actor->flags & ActorReady) {
            event->actor->lighting.renderFlags &= 0x7fffffff;
            ++event->phase;
        }
        break;
    case 4:
        if (!(event->actor->stateFlags & TargetDefeated))
            break;
        stageEventFlags |= 1;
        if (enterClearEvent(event->actor))
            ++event->phase;
    }
}

void clearStage30Layout0(ClearEvent *event)
{
    Actor *player = 0, *actor = 0;
    int i, participants, remaining, defeated;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    participants = remaining = 0;
    for (i = 0; i < stageActors.count; ++i) {
        actor = stageActors.actors[i];
        if (actor && actor->type) {
            if (actor->type->appearance == 71)
                continue;
            ++participants;
            if (actor->health > 0.0f)
                ++remaining;
        }
    }
    switch (event->phase) {
    case 0:
        if (remaining <= 2)
            ++event->phase;
        break;
    case 1:
        if (eventEligibility(player) == 7)
            break;
        i = defeated = 0;
        do {
            actor = stageActors.actors[i + 2];
            if (actor && (actor->stateFlags & TargetDefeated))
                ++defeated;
        } while (++i < participants - 2);
        if (defeated < participants - 2)
            break;
        startFade(gameFlags & Timing50Hz ? 25 : 30, ToBlack);
        controlLocks |= 9;
        ++event->phase;
        break;
    case 2:
        if (!fadeComplete())
            break;
        recordMissionTime(player->playerIndex);
        requestActorAction(player, 2);
        ++event->phase;
    }
}

void clearStage30Layout2(ClearEvent *event)
{
    Actor *player = 0, *entry = 0, *actor = 0;
    int i, defeated;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    case 0:
        if (!(missionFlags & 2))
            break;
        REMOVE_EXTRA_ENEMIES(4, 17);
    case 1:
        event->second = event->third = event->fourth = 0;
        ++event->phase;
    case 2:
        for (i = 0; i < stageActors.count; ++i) {
            entry = stageActors.actors[i];
            if (entry) {
                if (entry->actorIndex == 1)
                    event->second = entry;
                if (entry->actorIndex == 2)
                    event->third = entry;
                if (entry->actorIndex == 3)
                    event->fourth = entry;
            }
        }
        if (event->second && event->third && event->fourth) {
            event->second->alertState = 8;
            event->third->alertState = 8;
            event->fourth->alertState = 8;
            ++event->phase;
        }
        break;
    case 3:
        defeated = 0;
        if (event->second->health < 1.0f)
            ++defeated;
        if (event->third->health < 1.0f)
            ++defeated;
        if (event->fourth->health < 1.0f)
            ++defeated;
        if (defeated >= 3) {
            recordMissionTime(player->playerIndex);
            stageEventFlags |= 1;
            if (enterClearEvent(event->second))
                ++event->phase;
        }
    }
}
