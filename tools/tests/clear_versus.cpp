#include "lobby_results.h"
#include "multiplayer_menu.h"
#include "session_packet.h"

short versusTimeChoice;
VersusRecord versusRecord;
static int intro, verdict, menus, streakUpdate;
static unsigned queued, received;

int isSessionConnected() { return online; }
void updateLobbyStreaks(int winner) { streakUpdate = winner; }
void queueSessionSignal(unsigned flags) { queued |= flags; }
unsigned sessionSignals() { return received; }
void clearSessionSignal(unsigned flags) { received &= ~flags; }
MatchBanner *startVersusIntro(int *done)
{
    assert(done == &event.messageDone && !*done);
    ++intro;
    return nullptr;
}
MatchBanner *startVersusVerdict(int *done)
{
    assert(done == &event.messageDone && !*done);
    ++verdict;
    return nullptr;
}
MatchPanel *startVersusResults(int *done)
{
    assert(done == &event.messageDone && *done);
    ++menus;
    return nullptr;
}

static void beginVersus(int choice)
{
    reset(clearVersus, 0);
    intro = verdict = menus = banners = drawn = queued = received = 0;
    stageLayout = 0;
    currentStage = 10;
    versusTimeChoice = choice;
    createClearEvent();
    playerActors[1] = &target;
    tick();
    assert(!intro && !event.phase);
    target.flags = ActorActive;
    tick();
    assert(event.phase == 1 && controlLocks == 7 && intro == 1);
    event.messageDone = 1;
    tick();
    assert(event.phase == 2 && !controlLocks);
}

static void checkVersus()
{
    for (int rate : {50, 60}) {
        gameFlags = rate == 50 ? Timing50Hz : 0;
        for (int choice : {0, 1, 2}) {
            beginVersus(choice);
            // Single-precision division by 1.2 rounds the first two 50 Hz settings down.
            int expected = rate * 300 * (choice + 1) - (rate == 50 && choice < 2);
            assert(event.timeLeft == expected);
            event.timeLeft = 30 * rate;
            tick();
            assert(drawn == 3 && timerColor == 0x80808080);
            tick();
            assert(drawn == 6 && timerColor == 0x80000080 && !std::strcmp(second, "29"));
            event.timeLeft = 0;
            tick();
            assert(!banners && event.timeLeft == -1);
            tick();
            assert(banners == 1 && !event.timeLeft && event.phase == 100);
            event.messageDone = 1;
            tick();
            assert(menus == 1 && !event.messageDone && event.phase == 101);
            event.messageDone = choice + 1;
            tick();
            assert(event.phase == 102 && player.requests == (2 | (8 << choice)));
        }
    }
    versusRecord.firstWins = versusRecord.streak = 99;
    versusRecord.winner = HostWin;
    for (int winner : {HostWin, GuestWin, GuestWin, MatchDraw}) {
        beginVersus(3);
        tick();
        assert(!drawn && event.phase == 2);
        player.health = winner == HostWin;
        target.health = winner == GuestWin;
        target.requests = 4;
        tick();
        assert(verdict == 1 && event.phase == 100 && controlLocks == 7);
        assert(versusRecord.winner == winner && versusRecord.firstWins == 99);
        if (winner == HostWin)
            assert(versusRecord.streak == 99);
        else if (winner == GuestWin)
            assert(versusRecord.streak == versusRecord.secondWins);
        else
            assert(!versusRecord.streak && versusRecord.secondWins == 2);
    }
    online = 1;
    for (int winner : {GuestWin, HostWin, MatchDraw}) {
        beginVersus(1);
        player.health = winner == HostWin;
        target.health = winner == GuestWin;
        player.requests = 4;
        tick();
        tick();
        assert(event.phase == 1000 && queued == 4 && !verdict && drawn == 3);
        assert(streakUpdate == winner && !versusRecord.streak && versusRecord.secondWins == 2);
        received = 6;
        tick();
        assert(event.phase == 1001 && verdict == 1);
        event.messageDone = 1;
        tick();
        assert(event.phase == 101 && menus == 1 && received == 2);
    }
    online = 0;
    playerActors[1] = nullptr;
}
