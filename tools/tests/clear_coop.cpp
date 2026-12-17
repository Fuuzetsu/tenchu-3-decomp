#include "civilian.h"
#include "hud_frames.h"

MissionStats missionStats[2];
int recordingFrame, viewPlaybackFrame;
static int outcome, scoreDraws;

PacketCursor *clearPacketTexture(PacketCursor *cursor) { return cursor; }
PacketCursor *packetStatePair(PacketCursor *cursor, unsigned first, unsigned second)
{
    assert(first <= 1 && second == 1);
    return cursor;
}
int drawText(int x, int y, const char *text, int size)
{
    assert(x > 0 && y > 0 && text && !size);
    return ++scoreDraws;
}
MatchBanner *startMissionIntro(int *done)
{
    assert(done == &event.messageDone);
    *done = 0;
    ++intro;
    return nullptr;
}
MatchPanel *startMissionVerdict(int *done, int result)
{
    assert(done == &event.messageDone);
    assert(result == -1 || result == 1);
    outcome = result;
    *done = 0;
    ++verdict;
    return nullptr;
}

static void beginCoop(int stage, int network = 0)
{
    reset(nullptr, 0);
    online = network != 0;
    host = network == 1;
    gameFlags = SplitScreen;
    currentStage = stage;
    stageLayout = 0;
    intro = verdict = outcome = banners = icons = drawn = scoreDraws = queued = received = 0;
    missionStats[0] = missionStats[1] = {};
    stageActors.activeEnemies = 1;
    createClearEvent();
    playerActors[1] = nullptr;
    tick();
    playerActors[1] = &target;
    tick();
    assert(!intro && !event.phase);
    target.flags |= ActorActive;
    tick();
    assert(intro == 1 && event.phase == 1 && controlLocks == 7);
    event.messageDone = 1;
    tick();
    assert(event.phase == 2 && !controlLocks);
}

static void checkCoop()
{
    for (int scenario : {0, 1, 2}) {
        beginCoop(25);
        player.requests = scenario == 0 ? 4 : 0;
        stageActors.activeEnemies = scenario == 2;
        stageActors.alertLevel = 8;
        tick();
        assert(verdict == 1 && outcome == (scenario == 1 ? 1 : -1));
        tick();
        event.messageDone = scenario + 1;
        tick();
        assert(player.requests == ((scenario == 0 ? 4 : 0) | 2 | (8 << scenario)));
    }
    beginCoop(25, 1);
    target.requests = 4;
    assert(coopDefeatMask(&event) == 2);
    player.requests = 4;
    assert(coopDefeatMask(&event) == 3);
    tick();
    assert(event.phase == 1000 && queued == 0x4000 && !verdict);
    received = 5;
    tick();
    assert(event.phase == 4 && outcome == -1 && received == 1);

    beginCoop(24);
    decoy.position = civilianRoute[7];
    decoy.position.x += 45;
    decoy.health = 1;
    target.enemyTarget = &decoy;
    tick();
    assert(!verdict && stageActors.puppetActive && target.flags9c && target.puppetTimer);
    target.enemyTarget = nullptr;
    decoy.position.x -= 0.25f;
    tick();
    assert(outcome == 1 && (decoy.flags & ActorInEvent) && !target.flags9c && !target.puppetTimer);
    beginCoop(24);
    decoy.position = civilianRoute[7];
    tick();
    assert(outcome == -1);

    beginCoop(22);
    missionStats[1].regularKills = 1;
    tick();
    assert(!event.coopScore && scoreDraws == 3 && !outcome);
    missionStats[0].stealthKills = 16;
    stageActors.activeEnemies = 0;
    tick();
    assert(event.coopScore == 230 && outcome == -1 && event.phase == 3);
    beginCoop(22, 1);
    // One shared kill contributes 15 points from each player.
    missionStats[0].stealthKills = 14;
    missionStats[0].jointStealthKills = missionStats[1].jointStealthKills = 1;
    stageActors.activeEnemies = 0;
    tick();
    assert(event.phase == 2000 && queued == 0x2000 && !verdict);
    assert(objectiveFrames[0].value == 240);
    received = 4;
    tick();
    assert(outcome == 1 && !received && event.phase == 100);

    beginCoop(23, 1);
    player.bag.size = target.bag.size = 1;
    player.bag.slots[0].item = target.bag.slots[0].item = 51;
    player.bag.slots[0].count = 3;
    target.bag.slots[0].count = 2;
    tick();
    assert(icons == 1 && event.lastTotal == 5 && objectiveFrames[0].total == 5);
    assert(event.timeLeft == 35999 && timerColor == 0x80000080);
    ++target.bag.slots[0].count;
    tick();
    assert(event.phase == 2000 && icons == 2 && timerColor == 0x80808080);
    assert(objectiveFrames[0].total == 6 && objectiveFrames[0].value == 35999);

    objectiveClock = 1;
    beginCoop(20);
    missionStats[0].regularKills = 2;
    missionStats[1].stealthKills = 1;
    missionStats[0].jointStealthKills = missionStats[1].jointStealthKills = 1;
    missionStats[1].timesSpotted = 1;
    tick();
    assert(event.timeLeft == 21000 && drawn == 5);
    assert(event.lastRegularKills == 2 && event.lastStealthKills == 1);
    assert(event.lastJointStealthKills == 2 && event.lastSightings == 1);
    tick();
    assert(event.timeLeft == 20999);
    stageActors.activeEnemies = 0;
    stageActors.count = 1;
    tick();
    assert(!verdict);
    decoy.alertState = 16;
    tick();
    assert(outcome == 1);
    beginCoop(20, 1);
    event.timeLeft = 1;
    tick();
    assert(timerColor == 0x80000080 && objectiveFrames[0].value == 1);
    tick();
    assert(banners == 1 && queued == 0x8000 && !event.timeLeft && event.phase == 3);
    event.messageDone = 1;
    tick();
    assert(event.phase == 1000);
    received = 4;
    tick();
    assert(outcome == -1);
    objectiveClock = 0;
    online = host = 0;
    playerActors[1] = nullptr;
}
