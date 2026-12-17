#include "stage_resources.h"

static Actor fighters[10];
static ActorType fighterTypes[10];
static int pairs, placed, rounds, loads;
float healthBeforeChange[2], healthAfterChange[2];

static int spawnRoundActor(int index)
{
    static const int roster[] = {33, 44, 30, 41, 29, 83, 25, 27, 42, 43};
    assert(index == pairs && index < 10);
    fighters[index] = {};
    fighters[index].type = &fighterTypes[index];
    fighterTypes[index].character = roster[index];
    stageActors.actors[index] = &fighters[index];
    stageActors.count = ++pairs;
    return 1;
}

void positionPlayerPair(int index)
{
    assert(index == placed++);
}
void startStage21Pair(int index, signed char *ready)
{
    assert(index == ++loads && !*ready);
}
unsigned short changeGameMode(unsigned short next)
{
    return mode = next;
}
MatchBanner *startRoundIntro(int *done, int round)
{
    assert(round == rounds++ && !*done);
    return nullptr;
}

static void checkGuest()
{
    beginCoop(23, 2);
    assert(event.callback == clearGuest);
    objectiveFrames[0].value = 300;
    objectiveFrames[0].total = 4;
    tick();
    assert(event.firstCount == 4 && event.secondCount == 0 && event.timeLeft == 300);
    assert(icons == 1 && !verdict && !queued);
    received = 0x8000;
    tick();
    assert(event.phase == 3 && !received && !queued && banners == 1 && !event.timeLeft);
    tick();
    assert(!verdict);
    event.messageDone = 1;
    tick();
    assert(queued == 4 && outcome == -1 && event.phase == 100);

    beginCoop(22, 2);
    objectiveFrames[0].value = 245;
    received = 0x2001;
    tick();
    assert(queued == 4 && received == 1 && outcome == 1 && event.secondCount == 245);
    tick();
    assert(scoreDraws == 6);
    beginCoop(24, 2);
    received = 0x4000;
    tick();
    assert(queued == 4 && !received && outcome == -1);
}

static void startRounds(int side)
{
    reset(nullptr, 0);
    gameFlags = SplitScreen;
    currentStage = 21;
    intro = outcome = verdict = pairs = placed = loads = rounds = received = queued = 0;
    host = side == 1;
    online = side != 0;
    stageActors = {};
    playerActors[1] = &target;
    player.health = player.previousHealth = 70;
    player.maxHealth = 100;
    target.health = 95;
    target.flags = ActorActive;
    createClearEvent();
    assert(event.callback == (side == 2 ? clearStage21Guest : clearStage21));
    tick();
    assert(event.phase == 3 && intro == 1 && pairs == 2 && mode == 3);
}

static void enterRound(int index)
{
    if (!index)
        event.messageDone = 1;
    tick();
    assert(event.phase == 5 && rounds == index + 1 && controlLocks == 7);
    event.messageDone = 1;
    tick();
    assert(event.phase == 7 && !controlLocks);
}

static void checkRounds()
{
    inRounds = true;
    fadeReady = 1;
    for (int side : {0, 1, 2}) {
        startRounds(side);
        for (int i = 0; i < 5; ++i) {
            if (i) {
                tick();
                assert(event.phase == 1);
                tick();
                assert(event.phase == 2 && mode == 5 && loads == i);
                event.messageDone = 1;
                tick();
                assert(event.phase == 4 && pairs == (i + 1) * 2 && mode == 3);
            }
            enterRound(i);
            if (side == 2) {
                assert(!placed && player.health == 70 && target.health == 95);
                received = 0x2000;
            } else {
                assert(placed == i + 1 && player.health == (i ? 100 : 90) && target.health == 100);
                assert(healthBeforeChange[0] == 70 && healthAfterChange[0] == player.health);
                assert(fighters[i * 2].alertState == 8 && fighters[i * 2 + 1].alertState == 8);
                fighters[i * 2].stateFlags = TargetDefeated;
                tick();
                assert(event.phase == 7);
                fighters[i * 2 + 1].stateFlags = TargetDefeated;
            }
            tick();
            assert(event.phase == 8 && controlLocks == 7);
            assert((side == 2 && !received) || queued == 0x2000);
            queued = 0;
            tick();
            if (i < 4) {
                assert(event.phase == 9 && fighters[i * 2].removeRequested && fighters[i * 2 + 1].removeRequested);
            }
        }
        if (side == 1) {
            assert(event.phase == 2000 && !verdict);
            received = 4;
            tick();
        }
        assert(event.phase == 100 && outcome == 1 && verdict == 1);
        if (side == 2)
            assert(queued == 4);
        event.messageDone = 2;
        tick();
        assert(player.requests == 18);
        startRounds(side);
        enterRound(0);
        if (side == 2)
            received = 0x4000;
        else
            player.stateFlags = TargetDefeated;
        tick();
        if (side == 1) {
            assert(event.phase == 1000 && queued == 0x4000);
            received = 4;
            tick();
        }
        assert(event.phase == 100 && outcome == -1 && verdict == 1);
    }
    inRounds = false;
    playerActors[1] = nullptr;
    online = host = 0;
}
