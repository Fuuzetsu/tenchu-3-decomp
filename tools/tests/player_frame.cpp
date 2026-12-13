#include "actor_commands.h"
#include "camera_control.h"
#include "enemy.h"
#include "equipment.h"
#include "pause.h"
#include "player_frame.h"
#include "save.h"
#include "scene_actor.h"
#include "screen.h"
#include "stage_control.h"
#include <cassert>
#include <initializer_list>

SaveBuffer gameSave;
Actor *playerActors[2];
ActorAction enemyExitActions[114];
unsigned controlLocks;
int sessionHost, sessionConnected, onlineEnabled, remotePlayback, jointPlayback;
short currentStage;
float healthBeforeChange[2], healthAfterChange[2];

static Actor actor;
static ActorType type;
static Camera view, *camera = &view;
static int changed, cameraMode, suppressed, illuminated, damage, effect, item, clash, response;
static int inputs, ambient, exits, draws, stages, saves, steps, terrainMoves, drawMode, order;

int cameraRegionChanged(int) { return changed; }
int cameraState(int) { return cameraMode; }
int suppressMenuRepeat() { return suppressed; }
void playEnemyAmbient(Actor *) { ++ambient; }
void rechargeActor(Actor *) {}
void updateButtonB(Actor *) {}
int updateActorTimers(Actor *) { return 0; }
void drainEquipmentHealth(Actor *) {}
int checkStageResponse(Actor *) { return response; }
int checkActorDamage(Actor *) { return damage; }
int checkActorEffect(Actor *) { return effect; }
int checkActorItem(Actor *) { return item; }
int checkBladeClash(Actor *) { return clash; }
int readDirectionInput(Actor *a, int player)
{
    assert(a == &actor && player == a->playerIndex);
    return ++inputs;
}
int inEffectAction(Actor *) { return 0; }
static void onExit(Actor *) { ++exits; }
void updatePlayerLockOn(Actor *a)
{
    assert(!(a->flags & 0x4000000));
    order = 1;
}
static void before(Actor *) { assert(order++ == 1); }
static void action(Actor *a)
{
    assert(order++ == 2);
    assert(!a->movement.x && !a->movement.y && !a->movement.z);
    a->movement = {1, 2, 3, 0};
}
static void after(Actor *) { assert(order++ == 3); }
void updateActorAnimation(Actor *) { assert(order++ == 4); }
void updateActorPosition(Actor *) { assert(order++ == 5); }
void resolvePlayerContacts(Actor *a)
{
    assert(order++ == 6 && !(a->combatFlags & 0x100000));
}
int updateFallingActor(Actor *) { assert(order++ == 7); return ++steps; }
void moveOnTerrain(Actor *) { ++terrainMoves; }
void updateActorLights(Actor *) {}
int drawActorModel(ModelLighting *model, int mode)
{
    assert(model == &actor.lighting);
    drawMode = mode;
    return ++draws;
}
void updateEffectAction(Actor *) { assert(order++ == 8); }
void updateStage(Actor *a) { assert(!a->playerIndex); ++stages; }
void updateEventPlayer(void *) {}
void setActorAction(Actor *a, int value) { a->action = value; }
void playActorAnimation(Actor *a, int id, int blend) { assert(!blend); a->animation = id; }
void endAttack(Actor *a) { a->flags &= ~AttackActive; }
void setAttachmentVisibility(ModelLighting *, int visible, int alternate) { assert(visible && !alternate); }
int inLightVolume(const Vec4 *p) { assert(p == &actor.position); return illuminated; }
void saveCheckpoint() { assert(order == 9); ++saves; }

static void reset(int player = 0)
{
    actor = {};
    type = {};
    view = {};
    actor.preAction = before;
    actor.updateAction = action;
    actor.postAction = after;
    actor.type = &type;
    actor.cameraSlot = &camera;
    actor.playerIndex = player;
    actor.stagePosition = {20, 30, 40, 1};
    actor.previousPosition.w = 7;
    actor.flags = 0x4000000;
    actor.combatFlags = 0x100000;
    changed = cameraMode = suppressed = illuminated = damage = effect = item = clash = response = 0;
    inputs = ambient = exits = draws = stages = saves = steps = terrainMoves = drawMode = order = 0;
    sessionHost = sessionConnected = onlineEnabled = remotePlayback = jointPlayback = 0;
    currentStage = 0;
    gameMode = InMission;
    gameFlags = controlLocks = missionFlags = 0;
    playerFrameSteps = playerFramesReady = playerReadIndex = 0;
    gameSave.data = {};
    for (int i = 0; i < 2; ++i) {
        playerPort[i] = 1 - i;
        for (int j = 0; j < 8; ++j)
            gameSave.data.controls[i][j] = j;
        stickHeading[i] = 0;
        stickSpeed[i] = 2;
        sticks[i].all = 0x05060304;
        stickButtons[i] = recentStickButtons[i] = stickPressed[i] = 0;
    }
}

static void cameraCuts()
{
    reset();
    view.angles.y = 1;
    updateStagePlayer(&actor);
    assert(actor.stickHeading == 1 && !actor.holdCameraHeading);
    assert(actor.previousPosition.x == 20 && actor.previousPosition.w == 7);
    assert(terrainMoves == 1 && saves == 1 && stages == 1 && inputs == 1 && draws == 1);
    view.angles.y = -1;
    changed = 1;
    stickHeading[0] = 0.25f;
    updateStagePlayer(&actor);
    assert(actor.holdCameraHeading && actor.stickHeading == 1);
    changed = 0;
    stickHeading[0] = 0.7853982f;
    updateStagePlayer(&actor);
    assert(actor.holdCameraHeading && actor.stickHeading == 1 - stickHeading[0]);
    stickHeading[0] = 0.79f;
    updateStagePlayer(&actor);
    assert(!actor.holdCameraHeading && actor.stickHeading == -1 - stickHeading[0]);
    changed = 1;
    updateStagePlayer(&actor);
    stickSpeed[0] = 0;
    actor.lighting.rotation.y = 2;
    stickHeading[0] = 6.2831855f;
    updateStagePlayer(&actor);
    assert(!actor.holdCameraHeading && actor.stickHeading == 2);
}

static void controls()
{
    reset();
    gameSave.data.manualCamera[1] = 1;
    gameSave.data.controls[1][0] = 6;
    stickPressed[0] = ButtonX;
    updateStagePlayer(&actor);
    assert(actor.whiteButtonLatched && actor.buttons == WhiteButton);
    stickPressed[0] = 0;
    updateStagePlayer(&actor);
    assert(actor.buttons == WhiteButton);
    damage = 1;
    updateStagePlayer(&actor);
    assert(!actor.whiteButtonLatched && inputs == 2);
    damage = 0;
    stickButtons[0] = stickPressed[0] = recentStickButtons[0] = 0xe800 | Left | ButtonA;
    controlLocks = 32;
    updateStagePlayer(&actor);
    assert(actor.buttons == (Left | ButtonA) && actor.recentButtons == actor.buttons);
    assert(actor.pressedButtons == actor.buttons);
    cameraMode = 1;
    updateStagePlayer(&actor);
    assert(actor.buttons == ButtonA && !actor.stickSpeed && actor.stickAxes.all == 0x04040404);
    cameraMode = 0;
    controlLocks = 1;
    jointPlayback = 1;
    updateStagePlayer(&actor);
    assert(!actor.buttons && !actor.pressedButtons && actor.recentButtons == (Left | ButtonA));
    jointPlayback = 0;
    updateStagePlayer(&actor);
    assert(!actor.recentButtons);
    controlLocks = 0;
    pressedButtons[0] = menuButtons[0] = 1;
    suppressed = 1;
    updateStagePlayer(&actor);
    assert(!pressedButtons[0] && !menuButtons[0] && !actor.stickSpeed && !actor.buttons);
}

static void stageRules()
{
    for (unsigned mode : {0u, unsigned(Timing50Hz)}) {
        reset(1);
        currentStage = 22;
        actor.health = 50;
        gameFlags = mode;
        updateStagePlayer(&actor);
        assert(healthBeforeChange[1] == 50 && healthAfterChange[1] == actor.health);
        assert(actor.health == 50 - (mode ? 0.00333f : 0.00277f));
        actor.health = 1;
        updateStagePlayer(&actor);
        assert(actor.health == 1 && !stages);
    }
    reset();
    for (int i = 0; i < 31; ++i) {
        currentStage = i;
        updateStagePlayer(&actor);
        if ((i < 10 || i > 15) && i != 22) {
            assert(actor.lighting.viewDetail[0] == (i != 26 && i != 27));
            assert(actor.lighting.viewDetail[1] == actor.lighting.viewDetail[0]);
        }
    }
    assert(ambient == 6 && steps == 31);
    currentStage = 10;
    actor.stateFlags = 0x8000;
    updateStagePlayer(&actor);
    assert(ambient == 6);

    for (int character : {0, 104, 105}) {
        reset();
        type.character = character;
        enemyExitActions[character] = onExit;
        actor.action = 87;
        updateStagePlayer(&actor);
        assert(exits == (character != 0));
        actor.action = 0;
        response = 8;
        updateStagePlayer(&actor);
        assert(exits == (character != 0));
        response = 0;
        clash = 1;
        updateStagePlayer(&actor);
        assert(exits == (character ? 2 : 0) && inputs == 1);
    }
}

static void stageEvent()
{
    for (int mode : {35, 36, 42, 43, 49}) {
        reset();
        actor.lighting.flags = 0x20000;
        actor.flags = 0x800 | 64 | AttackActive;
        actor.forwardOffset = 6;
        actor.action = 80;
        actor.eventPhase = 1;
        actor.cameraMode = mode;
        actor.lockTarget = actor.partner = &actor;
        missionFlags = illuminated = 1;
        updateStagePlayer(&actor);
        assert(actor.update == updateEventPlayer && !actor.eventPhase && !actor.action);
        assert(!actor.partner && !actor.lockTarget && !(actor.flags & AttackActive));
        assert(actor.cameraMode == ((mode == 35 || mode == 43) ? mode : 0));
        assert(!terrainMoves && actor.stagePosition.x == 20 && actor.stagePosition.z == 40);
        assert(actor.position.y == 32 && actor.position.z == 34 && (actor.stateFlags & 1));
        assert((actor.combatFlags & InLightVolume) && drawMode == 0x3002);
        actor.flags |= ActorRemoved;
        illuminated = 0;
        updateStagePlayer(&actor);
        assert(draws == 1 && !(actor.combatFlags & InLightVolume));
    }
}

static void playback()
{
    reset(1);
    sessionHost = sessionConnected = onlineEnabled = 1;
    actor.buttons = ButtonA;
    updateStagePlayer(&actor);
    assert(!steps && !saves && !playerFrameSteps);
    remotePlayback = 1;
    updateStagePlayer(&actor);
    assert(actor.buttons == ButtonA && steps == 1 && playerFrameSteps == 1);
    jointPlayback = 1;
    playerReadIndex = 199;
    playerInputFrames[199].recent = ButtonX;
    redrawStagePlayer(&actor);
    assert(actor.recentButtons == ButtonX && recentButtons[1] == ButtonX && playerFrameSteps == 2);
    playerFramesReady = 1;
    controlLocks = 2;
    updateStagePlayer(&actor);
    assert(playerFrameSteps == 3 && !playerFramesReady && !playerReadIndex);
    assert(actor.recentButtons == ButtonX && !actor.buttons && !stages);
    reset();
    sessionHost = sessionConnected = onlineEnabled = remotePlayback = jointPlayback = 1;
    recentStickButtons[0] = Right;
    redrawStagePlayer(&actor);
    assert(actor.recentButtons == Right && stages == 1 && playerFrameSteps == 1);
}

int main()
{
    cameraCuts();
    controls();
    stageRules();
    stageEvent();
    playback();
}
