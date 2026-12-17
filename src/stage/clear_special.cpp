#include "clear_conditions.h"
#include "audio.h"
#include "fade.h"
#include "match_banner.h"
#include "mission.h"
#include "player_camera.h"
#include "results.h"
#include "save.h"
#include "screen.h"
#include "stage.h"
#include "stage_lesson.h"
#include "stage_scenery.h"
#include "stage_transition.h"

#define RESET_NEARBY()                                                 \
    stageActors.nearbyEnemies[0][0] = stageActors.nearbyEnemies[0][1] = \
        stageActors.nearbyEnemies[0][2] = 0

void clearStage16(ClearEvent *event)
{
    Actor *player = 0, *actor = 0;
    int total = 0, i, camera;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    if ((timeLimitFlags & 0x80) && event->phase <= 100)
        event->phase = 100;
    switch (event->phase) {
    case 0:
        if (sceneryEventIndex() < 3)
            break;
        i = 5;
        do {
            actor = stageActors.actors[i];
            if (!actor)
                continue;
            actor->removeRequested = 1;
        } while (++i < 11);
        RESET_NEARBY();
        i = 0;
        do {
            actor = stageActors.actors[1 + i];
            actor->alertState = 8;
        } while (++i < 2);
        ++event->phase;
        break;
    case 1:
        i = 0;
        do {
            actor = stageActors.actors[1 + i];
            if (actor->stateFlags & TargetDefeated)
                ++total;
        } while (++i < 2);
        if (total != 2)
            break;
        stageEventFlags |= 1;
        ++event->phase;
        break;
    case 2:
        if (sceneryEventIndex() == 3)
            break;
        i = 1;
        do {
            actor = stageActors.actors[i];
            if (!actor)
                continue;
            actor->removeRequested = 1;
        } while (++i < 4);
        RESET_NEARBY();
        actor = stageActors.actors[0];
        actor->alertState = 8;
        ++event->phase;
        break;
    case 3:
        actor = stageActors.actors[0];
        if (actor->health >= 1.0f)
            break;
        ++event->phase;
        break;
    case 4:
        actor = stageActors.actors[0];
        if (actor->stateFlags & 0x80) {
            camera = 24;
            bindCameraSubject(0, actor, 49, camera);
            ++event->phase;
        }
        break;
    case 5:
        actor = stageActors.actors[0];
        if (!(actor->stateFlags & TargetDefeated))
            break;
        player->requests |= 2;
        ++event->phase;
        break;
    case 100:
        startTimeUp(&event->messageDone);
        ++event->phase;
        break;
    case 101:
        if (!event->messageDone)
            break;
        requestActorAction(playerActors[0], 0x82);
    }
}

#define SHOW_LESSON()                                      \
    missionFlags |= 1;                                     \
    missionFlags |= 0x100;                                 \
    event->messageDone = 0;                                \
    startStageLesson(&event->messageDone, stageEventIndex)

#define LESSON_AREA(minX, maxX, minZ, maxZ)                 \
    if (actorState(player) & 0x200)                         \
        break;                                             \
    if (player->position.x > (minX) && player->position.x < (maxX) && \
        player->position.z > (minZ) && player->position.z < (maxZ)) { \
        SHOW_LESSON();                                     \
        ++event->phase;                                    \
    }

void clearStage28(ClearEvent *event)
{
    Actor *player = 0, *actor = 0;
    int total = 0, i, camera;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    if ((timeLimitFlags & 0x80) && event->phase <= 100)
        event->phase = 100;
    switch (event->phase) {
    case 0:
        stageEventIndex = 0;
        controlLocks |= 9;
        ++event->phase;
        break;
    case 1:
        if (getGameMode() == 3) {
            SHOW_LESSON();
            event->phase = 10;
        }
        break;
    case 10:
        if (!event->messageDone)
            break;
        if (!fadeComplete())
            break;
        event->phase = 20;
        break;
    case 20:
        LESSON_AREA(9870, 10840, -4790, -3180);
        break;
    case 21:
        if (!event->messageDone)
            break;
        if (!fadeComplete())
            break;
        event->phase = 30;
        break;
    case 30:
        LESSON_AREA(12900, 14000, -4130, -3180);
        break;
    case 31:
        if (!event->messageDone)
            break;
        if (!fadeComplete())
            break;
        event->phase = 40;
        break;
    case 40:
        LESSON_AREA(13175, 13640, -5000, -4675);
        break;
    case 41:
        if (!event->messageDone)
            break;
        ++event->phase;
        break;
    case 42:
        if (!fadeComplete())
            break;
        event->phase = 50;
        break;
    case 50:
        i = 0;
        do {
            actor = stageActors.actors[1 + i];
            if (actor->stateFlags & TargetDefeated)
                ++total;
        } while (++i < 4);
        if (total != 4)
            break;
        if (eventEligibility(player) == 7)
            break;
        SHOW_LESSON();
        ++event->phase;
        break;
    case 51:
        if (!event->messageDone)
            break;
        ++event->phase;
        break;
    case 52:
        ++event->phase;
        break;
    case 53:
        i = 0;
        do {
            actor = stageActors.actors[1 + i];
            if (!actor)
                continue;
            actor->removeRequested = 1;
        } while (++i < 4);
        RESET_NEARBY();
        actor = stageActors.actors[0];
        actor->alertState = 8;
        ++event->phase;
        break;
    case 54:
        if (loadLoopingMusic(63)) {
            playMusic(63);
            ++event->phase;
        }
        break;
    case 55:
        if (!fadeComplete())
            break;
        event->phase = 60;
        break;
    case 60:
        actor = stageActors.actors[0];
        if (actor->health >= 1.0f)
            break;
        if (gameSave.data.difficulty <= 0)
            requestActorAction(player, 0x400);
        ++event->phase;
        break;
    case 61:
        actor = stageActors.actors[0];
        if ((actor->stateFlags & 0x80) || (actor->stateFlags & TargetDefeated)) {
            camera = 24;
            bindCameraSubject(0, actor, 49, camera);
            ++event->phase;
        }
        break;
    case 62:
        actor = stageActors.actors[0];
        if (!(actor->stateFlags & TargetDefeated))
            break;
        recordMissionTime(player->playerIndex);
        missionFlags &= ~2;
        startFade(gameFlags & Timing50Hz ? 25 : 30, ToBlack);
        ++event->phase;
        break;
    case 63:
        if (!fadeComplete())
            break;
        player->requests |= 2;
        ++event->phase;
        break;
    case 100:
        startTimeUp(&event->messageDone);
        ++event->phase;
        break;
    case 101:
        if (!event->messageDone)
            break;
        requestActorAction(playerActors[0], 0x82);
    }
}
