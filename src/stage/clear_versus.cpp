#include "clear_conditions.h"
#include "controller.h"
#include "debug_text.h"
#include "enemy.h"
#include "linkage.h"
#include "lobby_results.h"
#include "match_banner.h"
#include "mission.h"
#include "multiplayer_menu.h"
#include "screen.h"
#include "session_packet.h"
#include "stage.h"

extern "C" int sprintf(char *out, const char *format, ...);

DATA_SECTION int versusFrames[] = {18000, 36000, 54000, 356400};

void drawVersusTimer(void *data)
{
    ClearEvent *event = (ClearEvent *)data;
    if (versusTimeChoice != 3)
        drawVersusTime(event->timeLeft, event->firstCount, event->secondCount, event->flashTime);
}

void drawVersusTime(int frames, int first, int second, int flash)
{
    int fps = 0, minute = 0, sec = 0;
    unsigned color;
    fps = gameFlags & Timing50Hz ? 50 : 60;
    minute = frames / 60 / fps;
    sec = frames / fps % 60;
    if (minute < 1 && sec < 30)
        color = 0x80000080;
    else
        color = 0x80808080;
    setTextMode(0);
    if (isSessionConnected()) {
        sprintf(debugText, "%2d", minute);
        drawColoredText(500, 15, debugText, 0, color);
        sprintf(debugText, "%02d", sec);
        drawColoredText(554, 15, debugText, 0, color);
        drawColoredText(536, 15, ":", 0, color);
    } else {
        sprintf(debugText, "%2d", minute);
        drawColoredText(276, 120, debugText, 0, color);
        sprintf(debugText, "%02d", sec);
        drawColoredText(330, 120, debugText, 0, color);
        drawColoredText(312, 120, ":", 0, color);
    }
}

void clearVersus(ClearEvent *event)
{
    int result;
    (void)result;
    switch (event->phase) {
    case 0:
        if (playerActors[1] && (playerActors[1]->flags & ActorActive)) {
            event->messageDone = 0;
            event->timeLeft = (int)(gameFlags & Timing50Hz ?
                versusFrames[versusTimeChoice] / 1.2f : versusFrames[versusTimeChoice]);
            startVersusIntro(&event->messageDone);
            ++event->phase;
        }
        break;
    case 1:
        if (event->messageDone) {
            controlLocks &= ~7;
            ++event->phase;
        }
        break;
    case 2:
        if (versusTimeChoice != 3) {
            drawVersusTimer(event);
            if (event->timeLeft-- < 0) {
                event->timeLeft = 0;
                event->messageDone = 0;
                startTimeUp(&event->messageDone);
                event->phase = 100;
                break;
            }
        }
        if ((playerActors[0]->requests & 4) || (playerActors[1]->requests & 4)) {
            if (onlineSessionActive()) {
                if (playerActors[0]->health < 1.0f && playerActors[1]->health < 1.0f)
                    versusRecord.winner = MatchDraw;
                else if (playerActors[0]->health < 1.0f)
                    versusRecord.winner = GuestWin;
                else if (playerActors[1]->health < 1.0f)
                    versusRecord.winner = HostWin;
                updateLobbyStreaks(versusRecord.winner);
            } else {
                if (playerActors[0]->health < 1.0f && playerActors[1]->health < 1.0f) {
                    versusRecord.winner = MatchDraw;
                    versusRecord.streak = 0;
                } else if (playerActors[0]->health < 1.0f) {
                    if (versusRecord.winner == GuestWin)
                        ++versusRecord.streak;
                    else {
                        versusRecord.winner = GuestWin;
                        versusRecord.streak = 1;
                    }
                    ++versusRecord.secondWins;
                } else if (playerActors[1]->health < 1.0f) {
                    if (versusRecord.winner == HostWin)
                        ++versusRecord.streak;
                    else {
                        versusRecord.winner = HostWin;
                        versusRecord.streak = 1;
                    }
                    ++versusRecord.firstWins;
                }
                if (versusRecord.firstWins > 99)
                    versusRecord.firstWins = 99;
                if (versusRecord.secondWins > 99)
                    versusRecord.secondWins = 99;
                if (versusRecord.streak > 99)
                    versusRecord.streak = 99;
            }
            controlLocks |= 7;
            if (onlineSessionActive()) {
                queueSessionSignal(4);
                event->phase = 1000;
                break;
            }
            event->messageDone = 0;
            startVersusVerdict(&event->messageDone);
            event->phase = 100;
        }
        break;
    case 100:
        if (event->messageDone) {
            startVersusResults(&event->messageDone);
            event->messageDone = 0;
            ++event->phase;
        }
        break;
    case 101:
        switch (event->messageDone) {
        case 1:
            requestActorAction(playerActors[0], 10);
            ++event->phase;
            break;
        case 2:
            requestActorAction(playerActors[0], 18);
            ++event->phase;
            break;
        case 3:
            requestActorAction(playerActors[0], 34);
            ++event->phase;
        }
        break;
    case 1000:
        if (sessionSignals() & 4) {
            event->messageDone = 0;
            startVersusVerdict(&event->messageDone);
            ++event->phase;
        }
        break;
    case 1001:
        if (event->messageDone) {
            startVersusResults(&event->messageDone);
            event->messageDone = 0;
            event->phase = 101;
            clearSessionSignal(4);
        }
    }
}
