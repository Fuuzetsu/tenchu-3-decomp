#include "body_list.h"
#include "clear_conditions.h"
#include "enemy.h"
#include "enemy_data.h"
#include "fade.h"
#include "mission_event.h"
#include "model_draw.h"
#include "results.h"
#include "save.h"
#include "screen.h"
#include "stage.h"
#include "stage_transition.h"

void clearStage9Layout1(ClearEvent *event)
{
    Actor *player = 0, *other = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    case 0:
        if (!(missionFlags & 2))
            break;
        event->actor = findClearActor(12);
        if (event->actor)
            ++event->phase;
        break;
    case 1:
        if (!(event->actor->health < 1.0f))
            break;
        stageEventFlags |= 1;
        if (enterClearEvent(event->actor)) {
            if (!(event->actor->flags & ActorDetached)) {
                detachActor(event->actor);
                event->actor->flags |= ActorDetached;
            }
            ++event->phase;
        }
        break;
    case 2:
        if (!(missionFlags & 2))
            break;
        event->actor = findClearActor(13);
        if (event->actor)
            ++event->phase;
        break;
    case 3:
        if (!(event->actor->health < 1.0f))
            break;
        if (!beginActorEvent(player))
            break;
        stageEventFlags |= 2;
        startFade(gameFlags & Timing50Hz ? 25 : 30, ToBlack);
        areaFadeFrames = gameFlags & Timing50Hz ? 25 : 30;
        ++event->phase;
        // Fall through to try the handoff on the first fade frame.
    case 4:
        if (enterClearEvent(event->actor))
            ++event->phase;
    }
}

void clearStage9Layout0(ClearEvent *event)
{
    Actor *player = 0, *other = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    case 0:
        if (!(missionFlags & 2))
            break;
        event->actor = findClearActor(12);
        if (event->actor)
            ++event->phase;
        break;
    case 1:
        if (!(event->actor->stateFlags & TargetDefeated))
            break;
        stageEventFlags |= 1;
        if (enterClearEvent(event->actor))
            ++event->phase;
        break;
    case 2:
        if (!(missionFlags & 2))
            break;
        event->actor = findClearActor(14);
        if (event->actor)
            ++event->phase;
        event->secondCount = gameFlags & Timing50Hz ? 1500 : 1800;
        break;
    case 3:
        event->actor->combatFlags |= 2;
        if (event->secondCount-- > 0)
            break;
        stageEventFlags |= 2;
        if (enterClearEvent(event->actor)) {
            event->actor->combatFlags &= ~2;
            ++event->phase;
        }
        break;
    case 4:
        if (!(missionFlags & 2))
            break;
        event->actor = findClearActor(14);
        if (event->actor)
            ++event->phase;
        break;
    case 5:
        if (!(event->actor->stateFlags & TargetDefeated))
            break;
        if (progress.flags[0] == 1) {
            stageEventFlags |= 4;
            event->phase = 10;
            break;
        }
        ++event->phase;
        // Fall through for the normal ending.
    case 6:
        stageEventFlags |= 4;
        if (enterClearEvent(event->actor))
            ++event->phase;
        break;
    case 10:
        if (!fadeComplete())
            break;
        reviveEnemy(event->actor);
        event->actor->alertState = 8;
        event->actor->combatFlags |= 0x8000;
        playActorAnimation(event->actor, 0, 0);
        setActorAction(event->actor, 0);
        event->actor->stateFlags = 0;
        ++event->phase;
        break;
    case 11:
        if (enterClearEvent(event->actor))
            ++event->phase;
        // Fall through for a second defeat and the closing fade.
    case 12:
        if (!(event->actor->stateFlags & TargetDefeated))
            break;
        ++event->phase;
    case 13:
        if (!beginActorEvent(player))
            break;
        stageEventFlags |= 8;
        startFade(gameFlags & Timing50Hz ? 25 : 30, ToBlack);
        areaFadeFrames = gameFlags & Timing50Hz ? 25 : 30;
        ++event->phase;
    case 14:
        if (enterClearEvent(event->actor))
            ++event->phase;
    }
}

void clearStage6Layout0(ClearEvent *event)
{
    Actor *player = 0, *other = 0;
    int total = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    case 0:
        if (!(missionFlags & 2))
            break;
        event->actor = findClearActor(21);
        if (event->actor)
            ++total;
        event->second = findClearActor(18);
        if (event->second)
            ++total;
        if (total > 1) {
            event->actor->alertState = 8;
            event->second->alertState = 8;
            ++event->phase;
        }
        break;
    case 1:
        if (!(event->actor->stateFlags & TargetDefeated)) {
            if (event->second->health > 1.0f && !(renderFrame & 3)) {
                event->second->health += 1.0f;
                if (event->second->health > event->second->maxHealth)
                    event->second->health = event->second->maxHealth;
            }
            break;
        }
        stageEventFlags |= 1;
        if (!(event->second->stateFlags & TargetDefeated) && !(event->second->flags & ActorDetached))
            unregisterActor(event->second);
        ++event->phase;
    case 2:
        if (enterClearEvent(event->actor)) {
            enterClearEvent(event->second);
            ++event->phase;
        } else {
            break;
        }
    case 3:
        event->actor = findClearActor(15);
        if (event->actor)
            ++event->phase;
        break;
    case 4:
        if (!(event->actor->stateFlags & TargetDefeated))
            break;
        stageEventFlags |= 2;
        ++event->phase;
        break;
    case 5:
        if (enterClearEvent(event->actor))
            ++event->phase;
    }
}

void clearStage4Layout0(ClearEvent *event)
{
    Actor *player = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    case 0:
        event->firstCount = 16;
        ++event->phase;
    case 1:
        if (!(missionFlags & 2))
            break;
        event->actor = findClearActor(event->firstCount);
        if (event->actor)
            ++event->phase;
        break;
    case 2:
        ++event->phase;
    case 3:
        switch (event->actor->enemyId) {
        case 8:
            if (!(event->actor->stateFlags & TargetDefeated))
                break;
            stageEventFlags |= 1;
            eventMask = eventMask;
            if (enterClearEvent(event->actor)) {
                event->firstCount = 17;
                event->phase = 1;
            }
            break;
        case 9:
            if (!(event->actor->stateFlags & TargetDefeated))
                break;
            stageEventFlags |= 2;
            eventMask = eventMask;
            ++event->phase;
        }
        break;
    case 4:
        if (!enterClearEvent(event->actor))
            break;
        ++event->phase;
    }
}

void clearStage2Layout0(ClearEvent *event)
{
    Actor *player = playerActors[0], *actor = 0;
    int i, result;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    case 0:
        if (!isSecondStageEvent()) {
            if (stage2DefeatPending()) {
                requestActorAction(player, 1);
                if (gameSave.data.difficulty <= 0)
                    requestActorAction(player, 0x400);
                event->phase = 99;
            }
            break;
        }
        ++event->phase;
    case 1:
        i = 0;
        do {
            actor = stageActors.actors[i + 8];
            if (actor)
                actor->removeRequested = 1;
        } while (++i < 6);
        i = 0;
        do {
            result = spawnPlacedEnemy(i + 14);
        } while (++i < 16);
        ++event->phase;
        break;
    case 2:
        if (isSecondStageEvent()) {
            if (!(stageEventFlags & 1))
                break;
            recordMissionTime(player->playerIndex);
            ++event->phase;
        }
    }
}

void clearStage0Layout2(ClearEvent *event)
{
    Actor *player = 0, *actor = 0;
    int i, total;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    case 0:
        if (!(missionFlags & 2))
            break;
        i = total = 0;
        do {
            actor = stageActors.actors[i];
            if (actor) {
                if (actor->type->character == 30) {
                    event->actor = actor;
                    event->actor->alertState = 8;
                    ++total;
                }
                if (actor->type->character == 41) {
                    event->second = actor;
                    event->second->alertState = 8;
                    ++total;
                }
            }
        } while (++i < stageActors.count);
        if (total < 2)
            break;
        ++event->phase;
        // Check the first target immediately.
    case 1:
        if (!(event->second->stateFlags & TargetDefeated))
            break;
        stageEventFlags |= 1;
        if (enterClearEvent(event->second))
            ++event->phase;
        break;
    case 2:
        if (!(event->actor->stateFlags & TargetDefeated))
            break;
        stageEventFlags |= 2;
        if (enterClearEvent(event->actor))
            ++event->phase;
    }
}

void clearStage0Layout1(ClearEvent *event)
{
    Actor *player = 0, *actor = 0;
    int removals[] = {29, 22, 22};
    int i, total;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    case 0:
        if (!(missionFlags & 2))
            break;
        i = total = 0;
        do {
            actor = stageActors.actors[i];
            if (actor) {
                if (actor->lighting.modelId == 11) {
                    event->actor = actor;
                    event->actor->alertState = 8;
                    ++total;
                }
                if (actor->lighting.modelId == 3) {
                    event->second = actor;
                    event->second->alertState = 8;
                    ++total;
                }
            }
        } while (++i < stageActors.count);
        if (total < 2)
            break;
        i = 0;
        do {
            actor = stageActors.actors[i + 9];
            if (actor)
                actor->removeRequested = 1;
        } while (++i < removals[enemyLayout]);
        ++event->phase;
        // Check the first target immediately.
    case 1:
        if (event->actor->health >= 75.0f)
            break;
        stageEventFlags |= 1;
        if (enterClearEvent(event->actor)) {
            if (!(event->actor->flags & ActorDetached)) {
                detachActor(event->actor);
                event->actor->flags |= ActorDetached;
            }
            ++event->phase;
        }
        break;
    case 2:
        if (!(event->second->health < 1.0f))
            break;
        stageEventFlags |= 2;
        if (enterClearEvent(event->second))
            ++event->phase;
    }
}

int checkStage3Defeats()
{
    Actor *actor = 0;
    int count = 0, i;
    for (i = 0; i < stageActors.count; ++i) {
        actor = stageActors.actors[i];
        if (actor && actor->enemyMode && (actor->flags & ActorReady) &&
            actor->enemyId == 58 && actor->health < 1.0f)
            ++count;
    }
    if (count >= 2)
        stageActors.hitFlags |= 1;
    return 0;
}

// The opening sequence calls this folded no-op before restoring music.
void endStage3Opening()
{
}

void clearStage3Layout0(ClearEvent *event)
{
    Actor *player = playerActors[0], *actor;
    int i, total;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    case 0:
        stageEventFlags |= 15;
        for (i = 0; i < stageActors.count; ++i) {
            event->actor = stageActors.actors[i];
            if (event->actor && event->actor->actorIndex == 1) {
                ++event->phase;
                return;
            }
        }
        event->actor = 0;
        break;
    case 1:
        if ((event->actor->stateFlags & TargetDefeated) && (event->actor->alertState & 16)) {
            missionFlags &= ~2;
            endStage3Opening();
            restoreStageMusic();
            ++event->phase;
        }
        break;
    case 2:
        stageEventFlags &= ~1;
        ++event->phase;
        break;
    case 3:
        ++event->phase;
        break;
    case 4:
        stageEventFlags |= 14;
        event->actor = event->second = event->third = 0;
        ++event->phase;
    case 5:
        for (i = 0; i < stageActors.count; ++i) {
            actor = stageActors.actors[i];
            if (actor) {
                if (actor->actorIndex == 2)
                    event->actor = actor;
                if (actor->actorIndex == 5)
                    event->second = actor;
                if (actor->actorIndex == 6)
                    event->third = actor;
            }
        }
        if (event->actor && event->second && event->third)
            ++event->phase;
        break;
    case 6:
        total = 0;
        if (event->actor->health < 1.0f) {
            stageEventFlags &= ~2;
            ++total;
        }
        if (event->second->health < 1.0f) {
            stageEventFlags &= ~4;
            ++total;
        }
        if (event->third->health < 1.0f) {
            stageEventFlags &= ~8;
            ++total;
        }
        if (total >= 3) {
            recordMissionTime(player->playerIndex);
            ++event->phase;
        }
    }
    checkStage3Defeats();
}

void clearStage3Layout1(ClearEvent *event)
{
    Actor *player = 0, *actor;
    int i;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    switch (event->phase) {
    case 0:
        stageEventFlags = 0;
        event->actor = event->second = event->third = 0;
        ++event->phase;
    case 1:
        if (!(missionFlags & 2))
            break;
        for (i = 0; i < stageActors.count; ++i) {
            actor = stageActors.actors[i];
            if (actor && actor->lighting.modelId == 23) {
                event->actor = actor;
                break;
            }
        }
        if (event->actor)
            ++event->phase;
        break;
    case 2:
        if (event->actor->health >= 1.0f)
            break;
        stageEventFlags |= 2;
        missionFlags &= ~2;
        if (enterClearEvent(event->actor))
            ++event->phase;
        break;
    case 3:
        if (stageEventFlags & 4) {
            recordMissionTime(player->playerIndex);
            ++event->phase;
        }
    }
    checkStage3Defeats();
}
