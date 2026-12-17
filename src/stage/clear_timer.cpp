#include "clear_conditions.h"
#include "debug_text.h"
#include "enemy.h"
#include "match_banner.h"
#include "mission.h"
#include "save.h"
#include "screen.h"
#include "stage.h"
#include "stage_transition.h"

extern "C" int sprintf(char *out, const char *format, ...);

void drawStage7Timer(void *data)
{
    ClearEvent *event = (ClearEvent *)data;
    if (missionFlags & 2)
        return;
    drawClearTime(event->timeLeft);
}

void drawClearTime(int frames)
{
    int fps = 0, minute = 0, sec = 0;
    unsigned color;
    fps = gameFlags & Timing50Hz ? 50 : 60;
    minute = frames / 60 / fps;
    sec = frames / fps % 60;
    if (minute < 1)
        color = 0x80000080;
    else
        color = 0x80808080;
    setTextMode(0);
    sprintf(debugText, "%2d", minute);
    drawColoredText(500, 15, debugText, 0, color);
    sprintf(debugText, "%02d", sec);
    drawColoredText(554, 15, debugText, 0, color);
    drawColoredText(536, 15, ":", 0, color);
}

void clearStage7Layout1(ClearEvent *event)
{
    Actor *player = 0, *other = 0;
    int total = 0;
    if (!clearPlayerAlive())
        return;
    player = playerActors[0];
    if (event->phase && event->phase != 100 && !(missionFlags & 1) &&
        event->enabled && getGameMode() != 5 && !(missionFlags & 2)) {
        drawStage7Timer(event);
        if (event->timeLeft-- <= 0) {
            controlLocks |= 7;
            if (gameSave.data.difficulty <= 0)
                requestActorAction(player, 0x400);
            event->timeLeft = 0;
            event->phase = 100;
        }
    }
    switch (event->phase) {
    case 0:
        if (!(missionFlags & 2))
            break;
        event->actor = findClearActor(19);
        if (event->actor)
            ++event->phase;
        event->timeLeft = gameFlags & Timing50Hz ? 60000 : 72000;
        break;
    case 1:
        if (!(event->actor->stateFlags & TargetDefeated))
            break;
        if (!(stageEventFlags & 2)) {
            stageEventFlags |= 2;
            ++event->phase;
        }
        break;
    case 2:
        if (enterClearEvent(event->actor))
            ++event->phase;
        break;
    case 3:
        if (!(missionFlags & 2))
            break;
        event->actor = findClearActor(17);
        if (event->actor)
            ++event->phase;
        break;
    case 4:
        if (!(event->actor->health < 1.0f))
            break;
        if (!(stageEventFlags & 4)) {
            stageEventFlags |= 4;
            ++event->phase;
        }
        break;
    case 5:
        if (enterClearEvent(event->actor))
            ++event->phase;
        break;
    case 100:
        requestActorAction(player, 1);
        ++event->phase;
    }
}

void clearStage26(ClearEvent *event)
{
    Actor *hero = 0;
    int count = 0;
    Actor *target = 0;
    if (!playerActors[0])
        return;
    hero = playerActors[0];
    switch (event->phase) {
    case 0:
        if (!(timeLimitFlags & 0x80))
            break;
        startTimeUp(&event->messageDone);
        ++event->phase;
        break;
    case 1:
        if (!event->messageDone)
            break;
        requestActorAction(playerActors[0], 0x82);
    }
}
