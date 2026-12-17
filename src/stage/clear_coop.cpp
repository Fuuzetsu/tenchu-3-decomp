#include "clear_conditions.h"
#include "civilian.h"
#include "controller.h"
#include "hud_frames.h"
#include "match_banner.h"
#include "results.h"
#include "screen.h"
#include "session_packet.h"
#include "stage.h"

int coopDefeatMask(ClearEvent *event)
{
    int mask = 0;
    if (playerActors[0]->requests & 4)
        mask |= 1;
    if (playerActors[1]->requests & 4)
        mask |= 2;
    return mask;
}

int allStageActorsDown()
{
    Actor *actor = 0;
    int total, i;
    i = total = 0;
    do {
        actor = stageActors.actors[i];
        if (actor && (actor->alertState & 16))
            ++total;
    } while (++i < stageActors.count);
    if (total < stageActors.count)
        return 0;
    return 1;
}

// Both players have to be present before any part of the mission runs.
#define COOP_PLAYERS(first, second)      \
    if (!playerActors[0])               \
        return;                         \
    if (!playerActors[1])               \
        return;                         \
    first = playerActors[0];            \
    second = playerActors[1]

#define COOP_INTRO()                                                      \
    case 0:                                                               \
        if (playerActors[1] && (playerActors[1]->flags & ActorActive)) {    \
            event->messageDone = 0;                                       \
            startMissionIntro(&event->messageDone);                       \
            controlLocks |= 7;                                            \
            ++event->phase;                                               \
        }                                                                 \
        break

// Online play defers the verdict until the peer acknowledges signal 4.
#define SIGNAL_RESULT(signal, phaseNumber)        \
    if (onlineSessionActive()) {                  \
        sendObjectiveSignal(signal);              \
        event->phase = phaseNumber;               \
        break;                                    \
    }

#define COOP_CHOICES()                                      \
    switch (event->messageDone) {                            \
    case 1:                                                  \
        requestActorAction(playerActors[0], 10);             \
        ++event->phase;                                      \
        break;                                               \
    case 2:                                                  \
        requestActorAction(playerActors[0], 18);             \
        ++event->phase;                                      \
        break;                                               \
    case 3:                                                  \
        requestActorAction(playerActors[0], 34);             \
        ++event->phase;                                      \
    }

#define PEER_VERDICT(verdict, next)                         \
    if (sessionSignals() & 4) {                             \
        startMissionVerdict(&event->messageDone, verdict);  \
        event->phase = next;                                \
        clearSessionSignal(4);                              \
    }

#define COOP_RESULTS(next)                   \
    case next:                               \
        COOP_CHOICES();                      \
        break;                               \
    case 1000:                               \
        PEER_VERDICT(-1, next);              \
        break;                               \
    case 2000:                               \
        PEER_VERDICT(1, next)

void clearStage25(ClearEvent *event)
{
    Actor *hero = 0, *partner = 0, *actor = 0;
    int defeated = 0;
    COOP_PLAYERS(hero, partner);
    switch (event->phase) {
    COOP_INTRO();
    case 1:
        if (event->messageDone) {
            controlLocks &= ~7;
            ++event->phase;
        }
        break;
    case 2:
        if (coopDefeatMask(event)) {
            SIGNAL_RESULT(2, 1000);
            startMissionVerdict(&event->messageDone, -1);
            ++event->phase;
            break;
        }
        if (stageActors.activeEnemies <= 0) {
            SIGNAL_RESULT(1, 2000);
            startMissionVerdict(&event->messageDone, 1);
            ++event->phase;
            break;
        }
        if (stageActors.alertLevel != 8)
            break;
        SIGNAL_RESULT(2, 1000);
        startMissionVerdict(&event->messageDone, -1);
        ++event->phase;
        break;
    case 3:
        ++event->phase;
        break;
    COOP_RESULTS(4);
    }
}

void clearStage24(ClearEvent *event)
{
    Actor *hero = 0, *partner = 0, *actor = 0;
    int done = 0, i;
    float dist;
    COOP_PLAYERS(hero, partner);
    switch (event->phase) {
    COOP_INTRO();
    case 1:
        if (event->messageDone) {
            controlLocks &= ~7;
            ++event->phase;
        }
        break;
    case 2:
        stageActors.puppetActive = 0;
        i = 0;
        do {
            actor = stageActors.actors[i + 1];
            if (actor) {
                if (actor->stateFlags & TargetDefeated)
                    continue;
                if (actor->enemyTarget == stageActors.actors[0]) {
                    actor->flags9c = 1;
                    actor->puppetTimer = 1;
                    stageActors.puppetActive = 1;
                } else {
                    actor->flags9c = 0;
                    actor->puppetTimer = 0;
                }
            }
        } while (++i < stageActors.count - 1);
        if (coopDefeatMask(event)) {
            SIGNAL_RESULT(2, 1000);
            startMissionVerdict(&event->messageDone, -1);
            ++event->phase;
            break;
        }
        if (stageActors.actors[0]->health < 1.0f) {
            SIGNAL_RESULT(2, 1000);
            startMissionVerdict(&event->messageDone, -1);
            ++event->phase;
            break;
        }
        dist = horizontalDistanceSquared(&civilianRoute[7], &stageActors.actors[0]->position);
        if (dist < 2025.0f) {
            SIGNAL_RESULT(1, 2000);
            startMissionVerdict(&event->messageDone, 1);
            stageActors.actors[0]->flags |= ActorInEvent;
            ++event->phase;
            break;
        }
        break;
    case 3:
        ++event->phase;
        break;
    COOP_RESULTS(4);
    }
}

// The banner precedes the failure verdict. A remote partner gets the
// time-up signal immediately and acknowledges the verdict separately.
#define COOP_TIMEOUT()                              \
    if (event->timeLeft-- <= 0) {                   \
        if (onlineSessionActive())                  \
            sendObjectiveSignal(3);                 \
        event->messageDone = 0;                     \
        startTimeUp(&event->messageDone);           \
        event->timeLeft = 0;                        \
        ++event->phase;                             \
        break;                                      \
    }

#define TIMED_RESULTS()                                     \
    case 3:                                                 \
        if (!event->messageDone)                            \
            break;                                          \
        if (onlineSessionActive()) {                        \
            event->phase = 1000;                            \
            break;                                          \
        }                                                   \
        startMissionVerdict(&event->messageDone, -1);       \
        event->phase = 100;                                 \
        break;                                              \
    COOP_RESULTS(100)

#define CHECK_COOP_DEFEAT()                                 \
    if (coopDefeatMask(event)) {                            \
        SIGNAL_RESULT(2, 1000);                             \
        startMissionVerdict(&event->messageDone, -1);       \
        event->phase = 100;                                 \
        break;                                              \
    }

void clearStage23(ClearEvent *event)
{
    Actor *hero = 0, *p2 = 0, *other = 0;
    int done = 0, sum;
    COOP_PLAYERS(hero, p2);
    switch (event->phase) {
    COOP_INTRO();
    case 1:
        if (event->messageDone) {
            controlLocks &= ~7;
            event->timeLeft = gameFlags & Timing50Hz ? 30000 : 36000;
            ++event->phase;
        }
        break;
    case 2:
        CHECK_COOP_DEFEAT();
        event->firstCount = carriedCount(10051, &hero->bag);
        event->secondCount = carriedCount(10051, &p2->bag);
        sum = event->firstCount + event->secondCount;
        if (event->lastTotal != sum) {
            event->lastTotal = sum;
            event->flashTime = 32;
        }
        drawStage23Status(event);
        if (onlineSessionActive())
            recordObjective(event);
        COOP_TIMEOUT();
        if (event->firstCount + event->secondCount < 6)
            break;
        SIGNAL_RESULT(1, 2000);
        startMissionVerdict(&event->messageDone, 1);
        event->phase = 100;
        break;
    TIMED_RESULTS();
    }
}

void clearStage20(ClearEvent *event)
{
    Actor *hero = 0, *partner = 0, *other = 0;
    int defeated = 0, amount;
    COOP_PLAYERS(hero, partner);
    switch (event->phase) {
    COOP_INTRO();
    case 1:
        if (event->messageDone) {
            controlLocks &= ~7;
            event->secondCount = 0;
            event->timeLeft = 18000;
            ++event->phase;
        }
        break;
    case 2:
        CHECK_COOP_DEFEAT();
        drawStage20Status(event);
        if (onlineSessionActive())
            recordObjective(event);
        COOP_TIMEOUT();

        // Time changes once per changed counter, regardless of the delta.
        amount = missionStats[0].regularKills + missionStats[1].regularKills;
        if (amount != event->secondCount) {
            event->timeLeft += 300;
            if (event->timeLeft < 0)
                event->timeLeft = 0;
            event->secondCount = amount;
        }
        amount = missionStats[0].stealthKills + missionStats[1].stealthKills;
        if (amount != event->flashTime) {
            event->timeLeft += 900;
            if (event->timeLeft < 0)
                event->timeLeft = 0;
            event->flashTime = amount;
        }
        amount = missionStats[0].penaltyCount + missionStats[1].penaltyCount;
        if (amount != event->lastPenaltyCount) {
            event->timeLeft += 2400;
            if (event->timeLeft < 0)
                event->timeLeft = 0;
            event->lastPenaltyCount = amount;
        }
        amount = missionStats[0].timesSpotted + missionStats[1].timesSpotted;
        if (amount != event->firstCount) {
            event->timeLeft -= 600;
            if (event->timeLeft++ >= 359940)
                event->timeLeft = 359940;
            event->firstCount = amount;
        }
        if (stageActors.activeEnemies <= 0) {
            if (!allStageActorsDown())
                break;
            SIGNAL_RESULT(1, 2000);
            startMissionVerdict(&event->messageDone, 1);
            event->phase = 100;
            break;
        }
        break;
    TIMED_RESULTS();
    }
}

void clearStage22(ClearEvent *event)
{
    int defeated, points, i;
    MissionStats *entry;
    Actor *hero = 0, *partner = 0, *actor = 0;
    entry = 0;
    defeated = 0;
    points = 0;
    COOP_PLAYERS(hero, partner);
    switch (event->phase) {
    COOP_INTRO();
    case 1:
        if (event->messageDone) {
            controlLocks &= ~7;
            event->timeLeft = 0;
            ++event->phase;
        }
        break;
    case 2:
        CHECK_COOP_DEFEAT();
        i = 0;
        do {
            if ((entry = &missionStats[i])) {
                points += entry->penaltyCount * 15;
                points += entry->stealthKills * 15;
                points += entry->regularKills * -10;
            }
        } while (++i < 2);
        if (event->secondCount != points) {
            event->secondCount = points;
            event->flashTime = 64;
        }
        if (event->secondCount < 0)
            event->secondCount = 0;
        drawStage22Status(event);
        if (onlineSessionActive())
            recordObjective(event);
        if (stageActors.activeEnemies <= 0) {
            if (points < 240) {
                SIGNAL_RESULT(2, 1000);
                startMissionVerdict(&event->messageDone, -1);
                ++event->phase;
            } else {
                SIGNAL_RESULT(1, 2000);
                startMissionVerdict(&event->messageDone, 1);
                event->phase = 100;
            }
            break;
        }
        break;
    case 3:
        drawStage22Status(event);
        event->phase = 100;
        break;
    case 100:
        drawStage22Status(event);
        COOP_CHOICES();
        break;
    case 1000:
        drawStage22Status(event);
        PEER_VERDICT(-1, 100);
        break;
    case 2000:
        drawStage22Status(event);
        PEER_VERDICT(1, 100);
    }
}
