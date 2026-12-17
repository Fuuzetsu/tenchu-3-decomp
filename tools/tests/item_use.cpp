// The item fixture supplies the original action, camera, animation and
// inventory code. Intercept the motion bank, input and stage boundaries.
#include "item_use.h"
#include "ledge.h"
#include "character.h"

AnimationChange actorAnimationChanges[128];
unsigned short activeSkills[2];
static int blendFrames, grabs, viewOverride;
static bool canGrab, ceiling;
static ActorFrameEvent *eventList;
static ActorType typeForUse;
static ActorAnimation animationsForUse[256];
static ActorAction actionsForUse[100];
static ActionBlend blendsForUse[100];
static ActorAttachment equipmentForUse;
static PlayerCamera hookView;
static Vec4 ledgeStart, ledgeStep;

void standByAction(Actor *) { assert(false); }
void idleActor(Actor *) {}
void overrideCameraState(int player, unsigned char state)
{
    assert(!player);
    viewOverride = state;
}

int blendModelAnimation(ModelLighting *model, int, unsigned, int frames)
{
    assert(model == &actor.lighting);
    return blendFrames = frames;
}

int actorMotionPosition(Vec4 *out, int bank, ModelLighting *model, int clip, int frame)
{
    assert(model == &actor.lighting && bank == 3 && clip == 2 && !frame);
    *out = {0, 4, 0, 1};
    return 1;
}

int playFrameEvents(Actor *owner, ActorFrameEvent *events)
{
    assert(owner == &actor);
    eventList = events;
    return 0;
}

int traceBodyStrict(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags)
{
    assert(body == &actor && mask == 0x840000 && !flags && !delta->x && !delta->z);
    hit->count = ceiling;
    hit->point.y = -70;
    return ceiling;
}

int tryGrabLedge(Actor *owner, Vec4 *step)
{
    assert(owner == &actor);
    ++grabs;
    ledgeStart = owner->position;
    ledgeStep = *step;
    if (canGrab)
        setActorAction(owner, 26);
    return canGrab;
}

static void prepareUse()
{
    actor = {};
    typeForUse = {};
    actor.type = &typeForUse;
    actor.animations = animationsForUse;
    actor.actionBlends = blendsForUse;
    actor.attachment = &equipmentForUse;
    actor.type->character = Ayame;
    typeForUse.actions = actionsForUse;
    typeForUse.behaviors = actionsForUse;
    for (auto &action : actionsForUse)
        action = idleActor;
    actionsForUse[62] = pullToGrapple;
    actor.animations[155] = {2, 3, 0};
    actor.cameraSlot = &primaryCamera;
    primaryCamera->eye = {0, 0, 0, 1};
    primaryCamera->target = {0, -10, -100, 1};
    primaryCamera->angles.y = 0.25f;
    actor.itemMotion.blendFrames = 9;
    actor.buttons = ButtonY;
    actor.action = 90;
    actor.stagePosition = actor.lighting.position = {0, 30, 0, 1};
    hookView.owner = hookView.subject = &actor;
    hookView.flags = LockView;
    playerCameras[0] = &hookView;
    placementFloor = grappleContact = {};
    floorHeight = 1000;
    markers = grabs = 0;
    canGrab = ceiling = false;
    eventList = nullptr;
    viewOverride = -1;
    online = host = gameFlags = 0;
    currentStage = 0;
    jointFourY = 0;
}

static WorldItem *readyHook(int id, ActorAction use)
{
    prepareUse();
    use(&actor);
    WorldItem *item = actor.interactionItem;
    assert(actor.phase == 1 && item && item->category == ItemCodeBase + id);
    assert(actor.animation == (id ? 103 : 153) && blendFrames == 9);
    assert(actor.cameraMode == (id ? 37 : 36) && actor.stateFlags == 16);
    assert(lastSound == (id ? 25 : 26) && viewOverride == (id ? 0 : -1));
    setupWorldItem(item);
    actor.flags |= AnimationEnded;
    use(&actor);
    assert(actor.phase == 2);
    markers = 0;
    int wait = id ? 4 : 21;
    for (int i = 1; i <= wait; ++i) {
        use(&actor);
        assert(actor.phase == (i < wait ? 2 : 3));
    }
    assert(actor.grapple.timer == wait && markers == (id ? wait : 0));
    return item;
}

static void checkHookCast()
{
    for (int id : {1, 2}) {
        auto use = id == 1 ? useIronSpike : useRetrievingHook;
        WorldItem *item = readyHook(id, use);
        actor.recentButtons = LeftTrigger;
        actor.buttons |= WhiteButton;
        use(&actor);
        assert(!actor.interactionItem && actor.phase == 9 && (item->flags & RetireItem));
        assert(actor.bag.size == 1 && actor.bag.slots[0].item == id && actor.bag.slots[0].count == 1);
        assert(lastSound == 3007 && viewOverride == 2);
        use(&actor);
        assert(actor.action == 3);
        releaseWorldItem(item);
        for (int model : {5, 6}) {
            item = readyHook(id, use);
            actor.buttons = 0;
            actor.animations[102].modelId = model;
            actor.lighting.rotation.y = 0.4f;
            use(&actor);
            int frame = id == 1 ? 16 : model == 6 ? 13 : 14;
            assert(actor.phase == 4 && actor.animation == 104 && actor.itemMotion.releaseFrame == frame);
            assert(viewOverride == 2 && actor.postAction == turnAimNegative && actor.viewHeading == 0.4f);
            actor.postAction(&actor);
            actor.postAction(&actor);
            assert(nearValue(actor.lighting.rotation.y, 0) && actor.postAction == idleActor);
            actor.lighting.frame = frame - 1;
            use(&actor);
            assert(actor.phase == 4 && item->action == holdWorldItem);
            ++actor.lighting.frame;
            use(&actor);
            assert(actor.phase == 5 && item->action == (id == 1 ? throwIronSpike : launchHook));
            actor.lighting.frame = 21;
            use(&actor);
            assert(actor.phase == 5 && eventList == hookEvents);
            ++actor.lighting.frame;
            use(&actor);
            assert(actor.phase == 6 && actor.animation == 207 && blendFrames == 6);
            item->flags |= model == 5 ? ItemCanBounce : ItemTriggered;
            use(&actor);
            assert(actor.animation == 204 && actor.phase == (model == 5 ? 8 : 7));
            if (model == 5) {
                actor.flags |= AnimationEnded;
                use(&actor);
                assert(actor.action == 3 && !(actor.lighting.motionFlags & 1));
            } else {
                actor.queuedInput = id == 1 ? 3 : 4;
                actor.lighting.frame = 19;
                use(&actor);
                assert(actor.phase == 7);
                ++actor.lighting.frame;
                use(&actor);
                assert(actor.action == (id == 1 ? 58 : 59) && actor.stateFlags == 2);
            }
            releaseWorldItem(item);
        }
    }
}

static WorldItem *launchGrapple()
{
    auto *item = readyHook(0, useGrapple);
    primaryCamera->target.y = -100;
    grappleContact.count = 1;
    grappleContact.face.flags = 4;
    grappleContact.point = {0, -300, -300, 1};
    useGrapple(&actor);
    assert(markers == 1 && marker.color[0].rgba == 0xc6d0d0d0u);
    assert(actor.phase == 3 && actor.grapple.range == 1070);
    actor.buttons = 0;
    useGrapple(&actor);
    assert(actor.phase == 4 && actor.animation == 154 && viewOverride == 2);
    assert(actor.postAction == turnAimPositive);
    actor.postAction(&actor);
    assert(actor.postAction == idleActor);
    actor.lighting.frame = 17;
    useGrapple(&actor);
    assert(actor.phase == 4 && eventList == grappleEvents);
    ++actor.lighting.frame;
    useGrapple(&actor);
    assert(actor.phase == 5 && item->action == moveGrapple && item->grapple.speed == 30);
    assert(item->launchPosition.y == 12 && actor.viewHeight == 30);
    assert(item->lighting.rotation.y == 0.25f);
    return item;
}

static void checkGrappleMiss()
{
    auto *item = readyHook(0, useGrapple);
    actor.buttons = WhiteButton;
    useGrapple(&actor);
    assert(actor.phase == 6 && !markers && viewOverride == 2);
    useGrapple(&actor);
    assert(actor.action == 3 && (item->flags & RetireItem) && !actor.interactionItem);
    releaseWorldItem(item);
    item = launchGrapple();
    item->flags |= ItemCanBounce;
    useGrapple(&actor);
    assert(actor.phase == 7 && !actor.interactionItem);
    useGrapple(&actor);
    assert(actor.phase == 7 && actor.cameraMode == 36);
    actor.flags |= AnimationEnded;
    useGrapple(&actor);
    assert(actor.action == 3 && !actor.cameraMode && lastSound == 3007);
    releaseWorldItem(item);
}

static WorldItem *startPull(int stage)
{
    auto *item = launchGrapple();
    item->flags |= ItemTriggered;
    useGrapple(&actor);
    assert(actor.phase == 5);
    actor.flags |= AnimationEnded;
    useGrapple(&actor);
    assert(actor.action == 62 && actor.updateAction == pullToGrapple && item->ownerAction == 62);
    assert(actor.stateFlags == 32 && !(actor.lighting.motionFlags & 1));
    actor.updateAction(&actor);
    assert(actor.phase == 1 && actor.animation == 155 && blendFrames == 12 && actor.cameraMode == 13);
    assert(actor.grappleHeight == 4 && actor.grapple.targetHeight == -300 && actor.grapple.position.z == -270);
    assert(actor.lighting.position.y == 120 && lastSound == 64);
    for (int i = 0; i < 10 && actor.phase == 1; ++i)
        pullToGrapple(&actor);
    assert(actor.phase == 2 && actor.lighting.rotation.x > 0.5f);
    pullToGrapple(&actor);
    assert(actor.phase == 2);
    actor.flags &= ~AnimationBlending;
    currentStage = stage;
    pullToGrapple(&actor);
    assert(actor.phase == 3 && !actor.pullFrames);
    assert(actor.postAction == (stage == 4 ? idleActor : advanceForwardOffset));
    actor.postAction(&actor);
    pullToGrapple(&actor);
    assert(actor.phase == 4 && actor.pullFrames == 1 && actor.movement.y < 0 && actor.movement.z < 0);
    assert(nearValue(length(&item->displacement), 20));
    return item;
}

static void checkPullEnd()
{
    auto *item = startPull(4);
    jointFourY = -300;
    placementFloor.count = 1;
    placementFloor.point.y = 80;
    pullToGrapple(&actor);
    assert(actor.phase == 5 && actor.animation == 70 && !actor.cameraMode && !grabs);
    assert(!actor.interactionItem && actor.preAction == levelGrapplePitch);
    for (int i = 0; i < 3; ++i)
        actor.preAction(&actor);
    assert(actor.preAction == idleActor && !actor.lighting.rotation.x);
    actor.flags |= AnimationEnded;
    pullToGrapple(&actor);
    assert(actor.action == 3 && !(actor.flags & 0x200000));
    releaseWorldItem(item);

    for (int success : {0, 1}) {
        item = startPull(0);
        jointFourY = -310;
        canGrab = success;
        pullToGrapple(&actor);
        assert(grabs == 1 && !actor.interactionItem && actor.action == (success ? 26 : 28));
        assert(ledgeStart.y == -370 && ledgeStart.z == 40 && ledgeStep.y == 90 && ledgeStep.z == -120);
        assert(actor.position.y == (success ? -370 : 30));
        releaseWorldItem(item);
    }
    item = startPull(0);
    actor.flags |= MovementBlocked;
    actor.turnGoal = 0.6f;
    pullToGrapple(&actor);
    assert(actor.action == 28 && actor.pullFrames == 5001 && !actor.interactionItem && !grabs);
    releaseWorldItem(item);

    item = startPull(0);
    actor.recentButtons = ButtonY;
    actor.pullFrames = 8;
    pullToGrapple(&actor);
    assert(actor.action == 62 && actor.pullFrames == 9);
    actor.lighting.worldMin.y = -90;
    actor.previousPosition.y = 10;
    ceiling = true;
    pullToGrapple(&actor);
    assert(actor.action == 32 && actor.animation == 71 && blendFrames == 32);
    assert(actor.stagePosition.y == 50 && actor.previousPosition.y == 30);
    assert(!actor.lighting.rotation.x && cancelGrapple(item) && (item->flags & RetireItem));
    assert(correctActorCeiling(&actor, &actor.stagePosition, 1) && actor.stagePosition.y == 50);
    releaseWorldItem(item);
}

static void checkAimHelpers()
{
    prepareUse();
    for (int x : {-1, 0, 1})
        for (int z : {-1, 0, 1})
            assert(nearValue(headingFromOffset(x, z), headingTo(10+x, 20+z, 10, 20)));
    assert(headingFromOffset(0, 0) < -1.57f);
    for (int direction : {-1, 1}) {
        startForwardOffset(&actor, 5 * direction, 3 * direction);
        advanceForwardOffset(&actor);
        assert(actor.forwardOffset == 3 * direction);
        advanceForwardOffset(&actor);
        assert(actor.forwardOffset == 5 * direction);
        Vec4 point = {};
        applyForwardOffset(&actor, &point);
        assert(point.z == -5 * direction);
        actor.offsetGoal = 0;
        reverseForwardOffset(&actor);
        reverseForwardOffset(&actor);
        assert(!actor.forwardOffset && !(actor.flags & 0x40));
    }
    actor.queuedInput = 1;
    typeForUse.character = Rikimaru;
    equipmentForUse.id = 5;
    assert(!tryQueuedAttack58(&actor));
    equipmentForUse.id = 1;
    assert(tryQueuedAttack58(&actor));
    typeForUse.character = Tesshu;
    assert(!tryQueuedAttack58(&actor));
    activeSkills[0] = UpperStraightCombo;
    assert(tryQueuedAttack58(&actor));
    actionsForUse[58] = standByAction;
    assert(!tryQueuedAttack58(&actor));
    activeSkills[0] = 0;
    float depth = 50;
    floorHeight = 80;
    assert(!probeActorGround(&actor, &depth));
    floorHeight = 79;
    assert(probeActorGround(&actor, &depth) && depth == -49);
}

#include "item_dispatch.cpp"
#include "eat_bait.cpp"
#include "item_recovery.cpp"
#include "aimed_items.cpp"
#include "equipment.cpp"
#include "scrolls.cpp"
#include "revival.cpp"

static void checkItemUse()
{
    checkHookCast();
    checkGrappleMiss();
    checkPullEnd();
    checkAimHelpers();
    checkItemDispatch();
    checkEatingBait();
    checkItemRecovery();
    checkAimedItems();
    checkEquipmentChanges();
    checkBow();
    checkScrolls();
    checkRevivalAction();
    checkItemTable();
    playerCameras[0] = nullptr;
}
