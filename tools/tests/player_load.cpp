#include "player_load.h"
#include "attachment_dust.h"
#include "bees.h"
#include "body_list.h"
#include "camera_control.h"
#include "character.h"
#include "clear_event.h"
#include "enemy.h"
#include "model_effects.h"
#include "muramasa.h"
#include "pause.h"
#include "player_camera.h"
#include "player_frame.h"
#include "results.h"
#include "screen.h"
#include "session_packet.h"
#include "sinm.h"
#include "smoke.h"
#include "snowfall.h"
#include "stage_drips.h"
#include "stage_hazards.h"
#include "stage_items.h"
#include "stage_rain.h"
#include "stage_ripple.h"
#include "stage_snow.h"
#include "stage_traps.h"
#include "thunder.h"
#include "trap_hands.h"
#include "view.h"

#include "arm_effect.h"
#include "eye_glow.h"
#include "oni_effect.h"
#include <cassert>
#include <cstring>

short currentStage, actorPauseCount;
unsigned gameFlags;
MissionStats missionStats[2];
Loadout loadouts[2];
ActorType *actorTypes[1];
Camera *primaryCamera, *secondaryCamera;
PlayerCamera *playerCameras[2];
float *alternateDirections[32], *standardDirections[32];
int onlineEnabled, cableConnected;

static Actor player;
static ActorType type;
static EquipmentAttachment equipment;
Camera cameras[4];
static PlayerCamera camera;
static ActorAction actions[10], behaviors[7];
static int online, host, modelReady, checkpoints, skills, attachments, visible, loaded;
static int cameraCharacter, infoPlayer, clears, deaths, negatives, scattered;
static unsigned effects;

enum {
    Storm = 1, Steam = 2, Ripple = 4, Spring = 8, Snow = 16, Lightning = 32,
    Walls = 64, Hives = 128, Drips = 256, Spray = 512, Hands = 1024, Mist = 2048,
    Traps = 4096, Haze = 8192, BubblesEffect = 16384, Sword = 32768, Aura = 65536,
    OniFire = 131072, OniLight = 262144, Eyes = 524288, Arm = 1048576
};

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    assert(callback == loadPlayer && priority == 100 && size == sizeof(Actor));
    assert(!std::strcmp(name, "PLAYER"));
    player = {};
    player.update = callback;
    return &player;
}
void requestCheckpoint() { ++checkpoints; }
void loadSkills(short index) { assert(index == player.playerIndex); ++skills; }
int loadActorModel(ModelLighting *model, int id, int mode)
{
    assert(model == &player.lighting && id == type.appearance && !mode);
    model->modelId = id;
    ++loaded;
    return modelReady;
}
void initModelAnimation(ModelLighting *model, int, int) { assert(model == &player.lighting); }
void jointPosition(Vec4 *out, ModelLighting *, int index) { assert(index == 1); *out = {0, -80, 0, 1}; }
ActorAttachment *createAttachment(int id, int mode, ModelLighting *model, Actor *actor)
{
    assert(id == type.attachmentId && mode == 5 && model == &player.lighting && actor == &player);
    ++attachments;
    return &equipment;
}
void setAttachmentVisibility(ModelLighting *model, int value, int alternate)
{
    assert(model == &player.lighting && !alternate);
    visible = value;
}
void idleActor(Actor *) {}
void updateClientPlayer(void *) {}
void redrawClientPlayer(void *) {}
void updateStagePlayer(void *) {}
void redrawStagePlayer(void *) {}
int onlineSessionActive() { return online; }
int isSessionHost() { return host; }
void createCameraController(int index, const Vec4 *position, float heading, int character)
{
    assert(index == player.playerIndex && position == &player.lighting.position);
    assert(position->w == 1 && heading == player.lighting.rotation.y);
    cameraCharacter = character;
}
void startPlayerInfo(int index) { infoPlayer = index; }
WorldItem *scatterLoadout(int index) { assert(index == player.playerIndex); ++scattered; return 0; }
ClearEvent *createClearEvent() { ++clears; return 0; }
Task *createDeathManager() { ++deaths; return 0; }
Task *createNegative(int index) { assert(index == player.playerIndex); ++negatives; return 0; }
PlayerCamera *createPlayerCamera(Actor *owner) { assert(owner == &player); return &camera; }
void playActorAnimation(Actor *actor, int animation, int blend)
{
    assert(actor == &player && !animation && !blend);
}

void startPlayerStorm(Actor *) { effects |= Storm; }
Breath *createBreath(ModelLighting *, float *) { effects |= Steam; return 0; }
RippleSource *createRippleSource(ModelLighting *) { effects |= Ripple; return 0; }
HotSpring *startHotSpring() { effects |= Spring; return 0; }
void startPlayerSnow(Actor *) { effects |= Snow; }
Thunder *createThunder(ModelLighting *) { effects |= Lightning; return 0; }
void startStage3Hazards() { effects |= Walls; }
BeeHive *startStageHives() { effects |= Hives; return 0; }
StageDrips *startStageDrips(const DripOrigin *origin)
{
    assert((const void *)origin == &player.stagePosition);
    effects |= Drips;
    return 0;
}
AttachmentDust *createAttachmentSpray(EquipmentAttachment *item, unsigned *flags, float scale)
{
    assert(item == &equipment && flags == &player.flags && scale == 1);
    effects |= Spray;
    return 0;
}
HandTrap *startHandTrap() { effects |= Hands; return 0; }
StageMist *createStageMist() { effects |= Mist; return 0; }
TrapMaster *startStageTraps() { effects |= Traps; return 0; }
StageHaze *startStageHaze() { effects |= Haze; return 0; }
Bubbles *createBubbles(ModelLighting *model, float *health)
{
    assert(model == &player.lighting && health == &player.health);
    effects |= BubblesEffect;
    return 0;
}
Muramasa *createMuramasa(EquipmentAttachment *item) { assert(item == &equipment); effects |= Sword; return 0; }
PowerAura *createTimedAura(ModelLighting *, short *time) { assert(time == &player.enrageTime); effects |= Aura; return 0; }
void createOniEffects(ModelLighting *, float *) { effects |= OniFire; }
OniAura *createOniAura(ModelLighting *) { effects |= OniLight; return 0; }
EyeGlow *createEyeEffect(ModelLighting *, float *) { effects |= Eyes; return 0; }
Task *createArmEffect(ModelLighting *, float *) { effects |= Arm; return 0; }

static void startAction(Actor *) {}
static void stage2Action(Actor *) {}
static void startBehavior(Actor *) {}

static void checkStart(short stage, int character, int index, int split, int session,
                       const Vec4 &start, unsigned expected, int appearance = 1)
{
    static ActorAnimation animations[1];
    type = {};
    type.character = character;
    type.appearance = appearance;
    type.attachmentId = 7;
    type.category = 1 + index;
    type.height = -165;
    type.radius = 38;
    type.guardDuration = 4;
    type.impactDuration = 11;
    type.textureSet = 5;
    type.animations = animations;
    type.actions = actions;
    type.behaviors = behaviors;
    actorTypes[0] = &type;
    actions[0] = startAction;
    actions[8] = stage2Action;
    behaviors[6] = startBehavior;
    primaryCamera = &cameras[0];
    secondaryCamera = &cameras[1];
    cameras[0].angles.y = 0.3f;
    cameras[1].angles.y = -1.2f;
    currentStage = stage;
    online = onlineEnabled = cableConnected = session != 0;
    host = session == 1;
    gameFlags = split ? SplitScreen : 0;
    playerLoadState[index] = 23;
    effects = 0;
    checkpoints = modelReady = skills = loaded = attachments = 0;
    clears = deaths = negatives = scattered = 0;
    infoPlayer = cameraCharacter = -1;
    visible = 1;
    Loadout &bag = loadouts[index];
    bag = {};
    bag.size = 2;
    bag.slots[0] = {21, 1, 0};
    bag.slots[1] = {45, 3, 0};
    bag.pickupTimer = 4;
    bag.pickupStatus = 5;
    MissionStats &stats = missionStats[index];
    std::memset(&stats, 1, sizeof(stats));
    playerActors[index] = createPlayer(index, 0);
    assert(playerActors[index] == &player && !activateActor(&player));
    player.update(&player);
    player.update(&player);
    assert(loaded == 2 && player.phase == 2 && !playerLoadState[index]);
    assert(bag.size == 1 && bag.slots[0].item == 45 && player.statusFlags == 1);
    assert(checkpoints == 1 && skills == 1 && !attachments);
    modelReady = 1;
    player.update(&player);
    assert(loaded == 3 && player.phase == 15 && player.flags == ActorReady);
    assert(!visible && attachments == 1 && player.localAnchor.y == -80);
    assert(player.health == 100 && player.maxHealth == 100 && player.previousHealth == 100);
    assert(healthAfterChange[index] == 100 && healthBeforeChange[index] == 100);
    assert(!player.collectedFunds && !stats.collectedFunds && player.guardTime == 32);
    assert(player.height == -165 && player.radius == 38 && player.lighting.textureSet == 5);
    assert(player.position.x == start.x && player.position.y == start.y && player.position.z == start.z);
    assert(player.position.w == 1 && player.lighting.rotation.y == start.w && player.viewHeading == start.w);
    assert(player.anchorA.x == start.x && player.anchorB.z == start.z && player.previousPosition.y == start.y);
    assert(player.directions == &playerDirections[index]);
    bool standard = character == 86 || character == 99 || character == 101;
    assert(player.directions->patterns == (standard ? standardDirections : alternateDirections));
    player.update(&player);
    assert(player.update == loadPlayer && !visible && !effects && infoPlayer == -1);
    assert(activateActor(&player));
    player.update(&player);
    assert(visible && infoPlayer == index && playerBodies[index] == &player);
    assert(player.update == (session == 2 ? updateClientPlayer : updateStagePlayer));
    assert(player.alternate == (session == 2 ? redrawClientPlayer : redrawStagePlayer));
    assert(player.normalUpdate == updateStagePlayer && player.normalAlternate == redrawStagePlayer);
    assert(player.behavior == (session == 2 ? nullptr : startBehavior));
    bool special = character == Tesshu && stage == 2;
    assert(player.updateAction == (special ? stage2Action : startAction));
    assert(player.phase == 0 && player.cameraMode == (special ? 9 : 0));
    assert(player.impactDuration == 88 && player.actorSerial == actorSerial);
    assert(player.cameraSlot == (index ? &secondaryCamera : &primaryCamera));
    assert(cameraCharacter == (character <= 2 ? character : 0) && playerCameras[index] == &camera);
    assert(player.stickCameraHeading == cameras[index].angles.y);
    assert(player.bag.equipped == 10034 + cameraCharacter * 3);
    assert(player.bag.size == 1 && player.statusFlags == 65 && !player.bag.pickupTimer && !player.bag.pickupStatus);
    assert(!stats.time && !stats.timesSpotted && !stats.stealthGauge && !stats.continuesUsed);
    assert(stats.character == 0x101 && !stats.regularKills && !stats.innocentsKilled);
    assert(clears == !index && deaths == !index && negatives == 1);
    assert(scattered == (stage == 4 && character == Tesshu));
    if (character == Tesshu)
        expected |= Aura;
    else if (!split)
        expected |= Sword;
    assert(effects == (expected | BubblesEffect));
}

int main()
{
    actions[8] = stage2Action;
    type.actions = actions;
    player.type = &type;
    startTesshuStage2(&player);
    assert(player.cameraMode == 9 && player.action == 8 && player.phase == 10);
    const unsigned solo[] = {Storm, Steam | Ripple | Spring | Snow, 0, Walls | Hives, Drips | Ripple | Spray,
                             Mist | Hands, Hives, Traps | Mist, Haze | Ripple | Spray, Haze | Ripple | Spray,
                             0, Ripple | Spray};
    for (int row = 0; row < 12; ++row) {
        for (int actor = 0; actor < 3; ++actor) {
            unsigned expected = solo[row];
            if (row == 2 && actor == Ayame)
                expected |= Lightning;
            if (row == 5 && actor == Tesshu)
                expected &= ~Hands;
            checkStart(row < 10 ? row : row + 19, actor, 0, 0, 0, storyStarts[row][actor], expected);
        }
    }
    checkStart(26, Rikimaru, 0, 0, 0, firstPlayerStarts[16], 0);
    checkStart(26, Ayame, 0, 0, 0, firstPlayerStarts[17], 0);
    checkStart(16, Ayame, 0, 0, 0, firstPlayerStarts[6], Storm);
    checkStart(11, Tesshu, 0, 0, 0, firstPlayerStarts[1], Mist);
    for (int stage = 10; stage <= 27; ++stage) {
        checkStart(stage, 86, 0, 1, 1, firstPlayerStarts[stage - 10], OniFire | OniLight, 17);
        checkStart(stage, 99, 1, 1, 2, secondPlayerStarts[stage - 10], Eyes | Arm, 31);
    }
    checkStart(13, 101, 1, 1, 0, secondPlayerStarts[3], 0, 20);
    assert(player.lighting.renderFlags & 0x1000);
}
