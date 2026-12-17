#include "trap_hands.h"
#include "actor_animation.h"
#include "actor_events.h"
#include "model.h"
#include "item_loss.h"
#include "timed_flash.h"
#include "stealth.h"
#include <cstring>

AnimationChange actorAnimationChanges[12];
unsigned stageSignals;
int jointPlayback;
static HandTrap hands;
static int handFrames;
static ClashWatch watch;
static StealthNeedle needle;
static bool rejectNeedle;
static int needlesDestroyed;
static LostItems lost;
static bool rejectLoss;
static int sounds, lastSound, flashCount, destroyed, lastEvent;
static float jointTurn;

ApiQuaternion::ApiQuaternion() {}
Model::Model() {}
Model::~Model() {}
void Model::rotateJoint(float x, float y, float z, int joint)
{
    assert(joint == 20 && !x && !y);
    jointTurn = z;
}
static int sessionHost;
int isSessionHost() { return sessionHost; }
int blendModelAnimation(ModelLighting *, int, unsigned, int frames) { assert(frames >= 1); return 1; }
void jointPosition(Vec4 *out, ModelLighting *model, int index)
{
    assert(index == 6 || index == 0 || index == 1 || index == 2 || index == 9 || index == 10 || index == 19 || index == 20 || index == 24 || index == 29);
    *out = model->position;
    out->x += 3;
    out->y += 7;
}
static ActorFrameEvent *lastTrack;
int playFrameEvents(Actor *, ActorFrameEvent *events)
{
    lastTrack = events;
    lastEvent = events[0].type;
    return 0;
}
void idleActor(Actor *) {}
int enemyAreaLayer(const Vec4 *, int layer) { return layer + 1; }
static int contactFallZone(const Vec4 *, int layer) { return layer == 5; }
void playActorSound(unsigned short id, CollisionBody *) { ++sounds; lastSound = id; }
TimedFlash *startTimedFlash(short hold, short fade)
{
    assert((hold == 4 && fade == 10) || (hold == 1 && fade == 1) || (hold == 2 && fade == 6));
    ++flashCount;
    return nullptr;
}
Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    if (callback == updateHandTrap) {
        assert(priority == 9150 && size == sizeof(hands) && !std::strcmp(name, "HANDS"));
        hands = {};
        hands.update = callback;
        return &hands;
    }
    if (callback == updateStealthNeedle) {
        assert(priority == 20000 && size == sizeof(needle) && !std::strcmp(name, "Hari"));
        if (rejectNeedle)
            return nullptr;
        needle = {};
        needle.update = callback;
        return &needle;
    }
    if (callback == dropLostItems) {
        assert(priority == 9350 && size == sizeof(lost) && !std::strcmp(name, "dropItm"));
        if (rejectLoss)
            return nullptr;
        lost = {};
        lost.update = callback;
        return &lost;
    }
    assert(callback == watchClash && priority == 9101 && size == sizeof(watch));
    assert(!std::strcmp(name, "TubChk"));
    watch.update = callback;
    return &watch;
}
void destroyTask(Task *task)
{
    if (task == &needle) {
        ++needlesDestroyed;
        return;
    }
    assert(task == &watch || task == &lost || task == &hands);
    ++destroyed;
}

static void dragActions()
{
    static Model model;
    for (int oldAction : {23, 24, 45}) {
        reset();
        first.action = oldAction;
        first.lighting.instance = &model;
        first.stateFlags = 0x8000;
        first.phaseFrame = 100;
        first.areaLayer = 4;
        registerFallenActor(&first);
        assert(tryDragBody(&player, 0));
        player.buttons = ButtonB | LeftTrigger;
        dragBodyAction(&player);
        assert(player.animation == 225 && player.phase == 1);
        draggedBodyAction(&first);
        assert(!fallenCount && first.partner == &player && player.partner == &first);
        assert(first.animation == 229 && first.phase == 1 && (first.flags & SharedAnimation));
        assert(first.lighting.position.x == player.lighting.position.x + 3);
        assert(first.lighting.position.y == player.lighting.position.y);
        player.flags |= AnimationEnded;
        dragBodyAction(&player);
        assert(player.phase == 2 && player.animation == 227 && lastEvent == FrameSound);
        draggedBodyAction(&first);
        assert(first.phase == 2 && first.animation == 231);
        player.stickSpeed = 2;
        player.stickAxes.axis[2] = 5;
        dragBodyAction(&player);
        assert(player.phase == 4 && player.animation == 228 && lastEvent == FrameEffect);
        assert((player.buttons & RightTrigger) && player.movement.z < -2.7f);
        draggedBodyAction(&first);
        assert(first.phase == 4 && first.animation == 232 && !(first.lighting.motionFlags & 1));
        for (int i = 0; i < 30; ++i)
            draggedBodyAction(&first);
        assert(jointTurn == 0.3926991f);
        player.stickAxes.axis[2] = 3;
        draggedBodyAction(&first);
        assert(jointTurn < 0.36f && jointTurn > 0.35f);
        player.stickAxes.axis[2] = 4;
        for (int i = 0; i < 30; ++i)
            draggedBodyAction(&first);
        assert(!jointTurn);
        player.buttons &= ~ButtonB;
        dragBodyAction(&player);
        draggedBodyAction(&first);
        assert(player.phase == 5 && first.phase == 5 && first.animation == 230);
        player.lighting.frame = 32;
        dragBodyAction(&player);
        assert(player.partner == &first);
        ++player.lighting.frame;
        dragBodyAction(&player);
        assert(!player.partner && !first.partner && player.phase == 6 && lastSound == 48);
        player.flags |= AnimationEnded;
        dragBodyAction(&player);
        assert(player.action == 3 && !(player.flags & AnchorsSet));
        draggedBodyAction(&first);
        assert(first.phase == 8 && first.preAction == idleActor && first.postAction == idleActor);
        draggedBodyAction(&first);
        assert(first.movement.y == 0.77f && lastEvent == FrameMaterialEffect);
        first.flags |= AnimationEnded | ActorLanded;
        first.landingPosition.y = 42;
        draggedBodyAction(&first);
        assert(first.action == oldAction && first.phaseFrame == 100 && first.areaLayer == 5);
        assert(first.phase == (oldAction == 23 ? 4 : oldAction == 24 ? 1 : 0));
        assert(first.stagePosition.y == 42 && (first.combatFlags & ForceInactiveArea));
        assert(fallenCount == 1 && fallenActors[0] == &first);
    }
}

static void startClash()
{
    reset();
    sounds = flashCount = destroyed = 0;
    player.flags = first.flags = AttackActive;
    player.damageFlags = first.damageFlags = 0x100000;
    assert(checkBladeClash(&player));
    player.updateAction(&player);
    first.updateAction(&first);
    assert(player.updateAction == leadBladeClash && first.updateAction == followBladeClash);
    assert(watch.owner == &player && flashCount == 1 && lastSound == 56);
    assert(player.partner == &first && first.partner == &player);
    assert(player.phase == 1 && first.phase == 1 && player.cameraMode == 49);
    assert(player.animation == 181 && first.animation == 181);
    assert(std::fabs(first.lighting.position.z + 110) < 0.001f);
}

static void clashActions()
{
    for (int frames : {100, 120}) {
        startClash();
        gameFlags = frames == 100 ? Timing50Hz : 0;
        for (int i = 0; i < frames; ++i) {
            player.pressedButtons = i % 4 ? 0 : ButtonX;
            first.pressedButtons = i % 10 ? 0 : ButtonX;
            player.updateAction(&player);
            first.updateAction(&first);
            assert(player.phase == 2 && first.phase == 2);
            assert(bool(player.lighting.renderFlags & 0x8000000) == (i >= 6));
            assert(player.clash.frames == frames - i - 1);
            watch.update(&watch);
            assert(!destroyed);
        }
        assert(player.clash.presses == frames / 4 && first.clash.presses == frames / 10);
        assert(lastSound == 66);
        roll = 89;
        player.updateAction(&player);
        first.updateAction(&first);
        assert(player.phase == 4 && first.phase == 5 && first.clash.outcome == 3);
        assert(!player.partner && !first.partner && player.animation == 182 && first.animation == 183);
        watch.update(&watch);
        assert(destroyed && (player.lighting.renderFlags & 0x10000000));
        player.type->clashFollowFrame = 17;
        player.lighting.frame = 16;
        player.recentButtons = ButtonX;
        player.updateAction(&player);
        assert(lastSound == 27 && player.phase == 5 && player.action == 74);
        player.lighting.frame = 17;
        player.updateAction(&player);
        assert(player.action == 60 && !(player.combatFlags & 64));
        first.flags |= AnimationEnded;
        first.updateAction(&first);
        assert(first.action == 3 && first.cameraMode == 49);
    }

    for (int lead : {-12, -11, -9, -8, -6, -5, -3, -2, 0, 2, 3, 5, 6, 8, 9, 11, 12}) {
        int cutoff = lead < -11 ? 10 : lead < -8 ? 20 : lead < -5 ? 30 : lead < -2 ? 40 :
                     lead > 11 ? 90 : lead > 8 ? 80 : lead > 5 ? 70 : lead > 2 ? 60 : 50;
        for (int sample : {cutoff - 1, cutoff}) {
            startClash();
            player.phase = 3;
            first.phase = 2;
            player.clash.presses = lead + 12;
            first.clash.presses = 12;
            roll = sample;
            player.updateAction(&player);
            first.updateAction(&first);
            bool won = sample < cutoff;
            assert(first.clash.outcome == (won ? 3 : 2));
            assert(player.phase == (won ? 4 : 6) && first.phase == (won ? 5 : 3));
            assert(first.clash.recovery == (won ? 16 : 5));
            if (!won) {
                first.recentButtons = ButtonX;
                first.lighting.frame = 16;
                first.updateAction(&first);
                assert(first.action == 60 && (first.lighting.motionFlags & 0x100));
            }
        }
    }
    startClash();
    first.stateFlags = 0;
    player.updateAction(&player);
    assert(player.phase == 6 && player.animation == 183 && player.landingBlend == 19);
    stageSignals = EndStage;
    watch.update(&watch);
    assert(destroyed == 1);
    stageSignals = 0;
}
