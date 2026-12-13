// Run the recovered controller adapter, polling and sequence matcher together.
// Simulate the platform state and the two shared zero-returning stubs.
#include "input.h"
#include "character.h"
#include "results.h"
#include "stage.h"
#include "screen.h"
#include "save.h"
#include <cassert>
#include <cmath>
#include <initializer_list>

ControllerPort controllerPorts[4];
unsigned short releaseLanguage;
int onlineEnabled, sessionConnected;
SaveBuffer gameSave;
static int warning;
GameProgress progress;
short currentStage;
unsigned short onlineSkills[2];
static int linesDrawn;

static int effectFrames, appearance;
Task *spawnChangeEffect(const Vec4 *, int frames) { effectFrames = frames; return nullptr; }
int setActorAppearance(ModelLighting *, int id) { appearance = id; return 1; }

static void testStatus()
{
    Actor actor = {};
    ActorType type = {};
    actor.type = &type;
    type.appearance = 7;
    currentStage = 3;
    actor.surface = 6;
    assert(actorMaterial(&actor) == 13 && playerSurfaceFlags(&actor) == 3);
    actor.statusFlags = 32;
    assert(playerSurfaceFlags(&actor) == 1);
    gameFlags = Timing50Hz;
    actor.effectFlags = 1;
    updateActorTimers(&actor);
    assert(effectFrames == 75 && !appearance);
    assert(actor.appearanceTimer == -1 && actor.effectTimer == -1);
    assert(playerStatus[0] == 1);
    updateActorTimers(&actor);
    assert(appearance == 7 && !actor.statusFlags && !actorEffect(&actor));
    assert(!playerStatus[0]);
    actor.rotation.y = -0.7853982f;
    assert(actorFacing(&actor) == 3);
    actor.rotation.y = 0.7853982f;
    assert(actorFacing(&actor) == 1);
}

int drawColoredText(int, int, const char *, int, unsigned)
{
    ++linesDrawn;
    return 1;
}

static void testSkills()
{
    Actor actor = {};
    ActorType type = {};
    actor.type = &type;
    playerActors[0] = &actor;
    actor.health = 0;
    actor.maxHealth = 100;
    restoreHealth(0);
    assert(actor.health == 0);
    actor.health = 32;
    restoreHealth(0);
    assert(healthBeforeChange[0] == 32 && actor.health == 100);

    for (int hero : {Rikimaru, Ayame}) {
        type.character = missionStats[0].character = hero;
        for (int stage = 0; stage < 10; ++stage) {
            assert(missionStage(hero, missionSlot(hero, stage)) == stage);
            currentStage = stage;
            assert(currentSkill(0) == stageSkills[hero][stage]);
        }
        currentStage = 30;
        assert(currentSkill(0) == Ukemi);
        activeSkills[0] = Ukemi | OpeningCombo | WrathOfHeaven;
        saveSkills(0, hero);
        assert(savedSkills(hero) == activeSkills[0]);
        activeSkills[0] = 0;
        loadSkills(0);
        assert(activeSkills[0] == (Ukemi | OpeningCombo | WrathOfHeaven));
        currentStage = 17;
        assert(!savedSkills(hero));
    }
    type.character = missionStats[0].character = Tesshu;
    currentStage = 0;
    loadSkills(0);
    assert(activeSkills[0] & UpperStraightCombo);
    gameFlags |= GamePaused;
    pressedButtons[0] = ButtonA;
    repeatButtons[0] = releasedButtons[0] = 0;
    assert(!updateSkillMenu(0));
    assert(linesDrawn == 18 && !(activeSkills[0] & UpperStraightCombo));
    pressedButtons[0] = 0;
    releasedButtons[0] = ButtonB;
    assert(updateSkillMenu(0));
    playerActors[0] = 0;
}

short gameplaySuspended() { return 0; }
void setWarning(int type) { warning = type; }
int padRequestState(unsigned, int) { return 0; }
int setMotorMap(unsigned, int, const unsigned char *) { return 0; }
float absoluteValue(float x) { return std::fabs(x); }
float headingXZ(float x, float z) { return std::atan2(x, z); }

static unsigned frame(int player, unsigned buttons)
{
    ControllerPort &port = controllerPorts[playerPort[player]];
    port.buttons = buttons & 255;
    for (int i = 0; i < 8; ++i)
        port.analog[i] = (buttons & (ButtonA << i)) ? 1 : 0;
    assert(pollInput(player));
    return checkInputCodes();
}

static unsigned healSequence(int player)
{
    unsigned result = 0;
    for (unsigned key : {Up, Down, Up, Down, ButtonX, ButtonX, ButtonX}) {
        assert(!frame(player, 0));
        assert(!result);
        result = frame(player, key);
    }
    return result;
}

static void testAssignments()
{
    playerPort[0] = playerPort[1] = UnassignedPort;
    assert(!hasTwoControllers() && !bothControllersPresent());
    controllerPorts[1].handle = &controllerPorts[1];
    controllerPorts[1].analog[0] = 1;
    controllerPorts[3].analog[0] = 255;
    selectPrimaryController();
    assert(playerPort[0] == 1 && !hasTwoControllers());
    controllerPorts[3].handle = &controllerPorts[3];
    selectPrimaryController();
    assert(playerPort[0] == 3 && hasTwoControllers() && !bothControllersPresent());
    playerPort[1] = 1;
    assert(bothControllersPresent());
    controllerPorts[1] = {};
    assert(!bothControllersPresent());
    controllerPorts[3] = {};
    selectPrimaryController();
    assert(playerPort[0] == 3);
}

static void testSharedInput()
{
    initInput();
    auto &a = controllerPorts[0];
    auto &b = controllerPorts[2];
    a.handle = &a;
    b.handle = &b;
    a.buttons = Left;
    b.analog[0] = 1;
    a.leftX = b.leftX = 7864;
    updateSharedInput();
    assert(sharedButtons == (Left | ButtonA) && sharedPressed == sharedButtons);
    assert(sharedMenuButtons == sharedButtons && sharedRepeatButtons == sharedButtons);
    assert(sharedStickSpeed == 0 && sharedPadData[6] == 127);
    for (int i = 1; i <= 26; ++i) {
        updateSharedInput();
        assert(!sharedPressed && !sharedReleased);
        assert(sharedRecentButtons == (i < 6 ? sharedButtons : 0));
        assert(sharedRepeatButtons == (i == 16 ? sharedButtons : 0));
        assert(sharedMenuButtons == (i == 26 ? sharedButtons : 0));
    }

    a.buttons = b.analog[0] = 0;
    a.leftX = b.leftX = 20000;
    b.rightY = -32768;
    updateSharedInput();
    assert(sharedReleased == (Left | ButtonA) && !sharedButtons);
    assert(sharedStickButtons == Left && sharedStickSpeed == 2 && sharedRightStickMoved);
    assert(sharedStickPressed == Left && sharedPadData[5] == 255);
    b.leftX = -20000;
    updateSharedInput();
    assert(!sharedStickSpeed && !sharedStickButtons && sharedRecentStickButtons == Left);
    b.handle = nullptr;
    updateSharedInput();
    assert(!sharedStickButtons && sharedStickSpeed == 2 && !sharedRightStickMoved);
    a.leftX = 22000;
    updateSharedInput();
    assert(sharedStickButtons == Right && sharedStickSpeed == 2);
    a = {};
    b = {};
    updateSharedInput();
    assert(!sharedMenuButtons && !sharedButtons && !sharedStickButtons);
}

int main()
{
    testAssignments();
    testSharedInput();
    setGameMode(InMission);
    assert(changeGameMode(ItemScreen) == InMission);
    assert(swapGameMode() == InMission);
    initTimers();
    advanceTimers(0, 0, 0);
    gameFlags |= GamePaused;
    advanceTimers(0, 0, 0);
    gameFlags &= ~GamePaused;
    timerFlags = 1;
    advanceTimers(0, 0, 0);
    timerFlags = 0;
    assert(getTimer(TotalFrames) == 3 && getTimer(UnpausedFrames) == 2);
    assert(getTimer(MissionFrames) == 1);
    initTimers();
    assert(!getTimer(TotalFrames) && getTimer(MissionFrames) == 1);
    assert(initInput());
    for (int p = 0; p < 2; ++p) {
        playerPort[p] = 3 - p;
        ControllerPort &port = controllerPorts[playerPort[p]];
        port.handle = &port;
        for (int i = 0; i < 4; ++i)
            assert(!frame(p, 0));
        assert(padType[p] == 7 && stickSpeed[p] == 0);
    }

    ControllerPort &first = controllerPorts[3];
    first.leftX = 32767;
    assert(!frame(0, Left | ButtonA));
    assert(stickSpeed[0] == 2 && stickButtons[0] == (Right | ButtonA));
    assert(repeatKeys(0) == (Left | Right | ButtonA));
    assert(!frame(0, Left | ButtonA));
    assert(!pressedButtons[0] && !repeatKeys(0));
    first.leftX = 0;
    assert(!frame(0, 0));
    assert(releasedButtons[0] == (Left | ButtonA));
    for (int i = 0; i < 3; ++i)
        frame(0, 0);
    assert(recentButtons[0] == (Left | ButtonA));
    frame(0, 0);
    assert(!recentButtons[0]);

    gameSave.data.vibration[3] = 1;
    vibrate(0, 0, 255, 2);
    frame(0, 0);
    assert(leftMotor[0] == 1 && rightMotor[0] == 1);
    frame(0, 0);
    assert(motorFrames[0] == 1);
    frame(0, 0);
    assert(leftMotor[0] == 0 && rightMotor[0] == 0);

    assert(!healSequence(0));
    gameFlags |= GamePaused;
    assert(healSequence(0) == HealFirst);
    frame(0, 0);
    assert(!healSequence(1));
    gameFlags |= SplitScreen;
    assert(healSequence(1) == HealSecond);
    frame(1, 0);
    gameFlags &= ~SplitScreen;
    for (unsigned held : {LeftTrigger | RightTrigger | WhiteButton, LeftTrigger | RightTrigger}) {
        for (unsigned key : {Left, Left, Left, Right}) {
            assert(!frame(0, held));
            assert(!frame(0, held | key));
        }
        assert(!frame(0, held));
        assert(frame(0, held | ButtonX) == ((held & WhiteButton) ? 0u : unsigned(FillStealth)));
        frame(0, 0);
    }

    first.handle = 0;
    assert(!pollInput(0));
    assert(warning && !(gameFlags & PlayerOneConnected) && !inputPhase[0]);
    testSkills();
    testStatus();
}
