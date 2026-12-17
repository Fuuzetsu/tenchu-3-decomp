#include "clear_conditions.h"
#include "controller.h"
#include "enemy.h"
#include "fade.h"
#include "hud_frames.h"
#include "linkage.h"
#include "match_banner.h"
#include "screen.h"
#include "session_packet.h"
#include "stage.h"
#include "stage_resources.h"

#include "coop_flow.inl"

DATA_SECTION int stage21Round = 0;
DATA_SECTION int guestRound = 0;
DATA_SECTION int roundCharacters[5][2] = {
    {33, 44}, {30, 41}, {29, 83}, {25, 27}, {42, 43}
};

int spawnRoundPair(int round)
{
    int i = 0;
    do {
        spawnPlacedEnemy(i + round * 2);
    } while (++i < 2);
    return 1;
}

int removeRoundPair(int round)
{
    int i = 0;
    do {
        stageActors.actors[i + round * 2]->removeRequested = 1;
    } while (++i < 2);
    return 1;
}

void clearStage21(ClearEvent *event)
{
    Actor *player = 0, *actor = 0;
    int i;
    switch (event->phase) {
#define PLACE_PLAYERS
#define ROUND_INDEX stage21Round
#include "round_intro.inl"
#undef PLACE_PLAYERS
    case 5:
        if (!event->messageDone)
            break;
        controlLocks &= ~7;
        i = 0;
        do {
            player = playerActors[i];
            if (player) {
                player->health += 20.0f;
                if (player->health >= player->maxHealth)
                    player->health = player->maxHealth;
                healthBeforeChange[i] = player->previousHealth;
                healthAfterChange[i] = player->health;
            }
        } while (++i < 2);
        ++event->phase;
    case 6:
        event->second = 0;
        event->actor = 0;
        for (i = 0; i < stageActors.count; ++i) {
            actor = stageActors.actors[i];
            if (actor) {
                if (actor->type->character == roundCharacters[stage21Round][0])
                    event->actor = actor;
                if (actor->type->character == roundCharacters[stage21Round][1])
                    event->second = actor;
            }
            if (event->actor && event->second)
                break;
        }
        event->second->alertState = 8;
        event->actor->alertState = 8;
        ++event->phase;
    case 7:
        if ((playerActors[0]->stateFlags & TargetDefeated) || (playerActors[1]->stateFlags & TargetDefeated)) {
            SIGNAL_RESULT(2, 1000);
            startMissionVerdict(&event->messageDone, -1);
            event->phase = 100;
            break;
        }
        if ((event->actor->stateFlags & TargetDefeated) && (event->second->stateFlags & TargetDefeated)) {
            controlLocks |= 7;
            ++event->phase;
            sendObjectiveSignal(1);
        }
        break;
    case 8:
        ++stage21Round;
        if (stage21Round < 5) {
            ++event->phase;
            startFade(gameFlags & Timing50Hz ? 25 : 30, ToBlack);
            removeRoundPair(stage21Round - 1);
        } else {
            if (onlineSessionActive()) {
                event->phase = 2000;
                break;
            }
            startMissionVerdict(&event->messageDone, 1);
            event->phase = 100;
            event->messageDone = 0;
        }
        break;
    case 9:
        if (!fadeComplete())
            break;
        event->phase = 1;
        break;
    COOP_RESULTS(100);
    }
}

void clearStage21Guest(ClearEvent *event)
{
    Actor *player = 0, *actor = 0;
    switch (event->phase) {
#define ROUND_INDEX guestRound
#include "round_intro.inl"
    case 5:
        if (!event->messageDone)
            break;
        controlLocks &= ~7;
        ++event->phase;
    case 6:
        ++event->phase;
    case 7:
        switch (readObjectiveSignal()) {
        case 1:
            controlLocks |= 7;
            ++event->phase;
            break;
        case 2:
            startMissionVerdict(&event->messageDone, -1);
            event->phase = 100;
            queueSessionSignal(4);
        }
        break;
    case 8:
        ++guestRound;
        if (guestRound < 5) {
            ++event->phase;
            startFade(gameFlags & Timing50Hz ? 25 : 30, ToBlack);
            removeRoundPair(guestRound - 1);
        } else {
            startMissionVerdict(&event->messageDone, 1);
            event->phase = 100;
            queueSessionSignal(4);
            event->messageDone = 0;
        }
        break;
    case 9:
        if (!fadeComplete())
            break;
        event->phase = 1;
        break;
    case 100:
        COOP_CHOICES();
    }
}
