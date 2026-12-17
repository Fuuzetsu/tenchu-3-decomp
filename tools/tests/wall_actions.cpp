// Run the action callbacks through the player dispatch table after attaching.
#include "continue.h"
#include "item_manager.h"
#include "model_pool.h"
#include "stage_callbacks.h"

unsigned stageEffectFlags;
Model::Model() {}
Model::~Model() {}
ModelAttachment::ModelAttachment() {}
ModelAttachment::~ModelAttachment() {}
ApiQuaternion::ApiQuaternion() {}
ModelAttachment activeCloth[2];
static Model wallModel;
static int alerts, cameraChanges, cameraRefreshes, itemRequests;

int playItemAlert(CollisionBody *source, short player)
{
    assert(source == &actor && player == actor.playerIndex);
    ++alerts;
    return 1;
}

void changeCameraMode(int player, int mode, int param, const Vec4 *position, float angle, int unused, int reset)
{
    assert(!player && !mode && !param && !unused && reset);
    assert(position == &actor.lighting.position && std::fabs(std::fabs(angle) - pi) < 1e-4f);
    ++cameraChanges;
}

void refreshPlayerCamera(short player)
{
    assert(player == 0);
    ++cameraRefreshes;
}

int useActorItem(Actor *owner)
{
    assert(owner == &actor);
    ++itemRequests;
    return 1;
}

static void enterWall(int character = Rikimaru)
{
    setupFall();
    clingSurface();
    actions[63] = wallClingAction;
    actions[64] = wallJumpAction;
    actions[65] = wallJumpBackAction;
    actions[66] = wallJumpLeftAction;
    actions[67] = wallJumpRightAction;
    type.character = character;
    actor.lighting.instance = &wallModel;
    actor.animations = animations;
    actor.actionBlends = blends;
    actor.attachment = &attachment;
    actor.buttons = LeftTrigger;
    actor.stickAxes.axis[0] = 4;
    actor.lighting.rotation.y = 0.1f;
    stageActors.alertLevel = 0;
    assert(tryWallCling(&actor, 0, pi));
    assert(actor.updateAction == wallClingAction);
    actor.updateAction(&actor);
    assert(actor.phase == 1 && actor.alignTime == 12 && actor.animation == 146);
    for (int i = 0; i < 12; ++i)
        actor.updateAction(&actor);
    assert(actor.phase == 1 && actor.alignTime == 0);
    actor.updateAction(&actor);
    assert(actor.phase == 2 && (actor.stateFlags & 8) && actor.cameraMode == 21);
    assert(actor.alignTime == -1 && actor.lighting.rotation.y == actor.wall.heading);
}

static void checkWallCloth()
{
    for (int character : {Rikimaru, Ayame}) {
        for (bool release : {false, true}) {
            enterWall(character);
            actor.pressedButtons = LeftThumb;
            assert(!wantsWallCamouflage(&actor));
            activeSkills[0] = WallCamouflage;
            actor.updateAction(&actor);
            assert(actor.wall.state == 30 && actor.itemMotion.resumeAnimation == 146);
            actor.pressedButtons = 0;
            actor.updateAction(&actor);
            assert(actor.usingCamouflage && actor.animation == 233 && actor.wall.state == 31);
            actor.lighting.frame = character == Ayame ? 53 : 78;
            actor.fadeTimer = 3;
            actor.updateAction(&actor);
            assert(!wallModel.clothEnabled && actor.fadeTimer == 3);
            assert(eventFrame == (character == Ayame ? 22 : 36));
            ++actor.lighting.frame;
            actor.updateAction(&actor);
            assert(wallModel.clothEnabled && activeCloth[0].owner == &wallModel && !actor.fadeTimer);
            assert(actor.lighting.renderFlags & 0x80000000);
            actor.lighting.frame = 116;
            actor.flags |= AnimationEnded;
            actor.updateAction(&actor);
            assert(actor.animation == 234 && (actor.stateFlags & 0x200000));
            actor.updateAction(&actor);
            assert(actor.wall.state == 32);
            if (release)
                actor.buttons = 0;
            else
                actor.pressedButtons = LeftThumb;
            actor.updateAction(&actor);
            assert(actor.animation == 235 && actor.wall.state == (release ? 35 : 33));
            actor.lighting.frame = character == Ayame ? 8 : 10;
            actor.updateAction(&actor);
            assert(wallModel.clothEnabled && !(actor.stateFlags & 0x200000));
            assert(eventFrame == (character == Ayame ? 8 : 12));
            ++actor.lighting.frame;
            actor.flags |= AnimationEnded;
            actor.updateAction(&actor);
            assert(!wallModel.clothEnabled && !activeCloth[0].owner);
            assert(!(actor.lighting.renderFlags & 0x80000000));
            if (!release) {
                assert(actor.animation == 236 && actor.wall.state == 34);
                actor.flags |= AnimationEnded;
                actor.updateAction(&actor);
            }
            assert(actor.wall.state == 36);
            actor.updateAction(&actor);
            assert(!actor.usingCamouflage && actor.animation == 146 && actor.wall.state == 0);
        }
    }
}

static void checkWallJumps()
{
    Camera camera = {};
    Camera *view = &camera;
    view->angles.y = -pi;
    for (auto test : {0, 1, 2, 3}) {
        enterWall();
        actor.cameraSlot = &view;
        const float angles[] = {pi, 0, -pi / 4, pi / 4};
        const int motion[] = {142, 143, 144, 145};
        const float direction[] = {0, -pi, -pi / 2, pi / 2};
        ActorFrameEvent *events[] = {wallJumpEvents, wallJumpBackEvents, wallJumpLeftEvents, wallJumpRightEvents};
        actor.recentButtons = ButtonA;
        actor.jumpHeading = angles[test];
        actor.updateAction(&actor);
        assert(actor.action == 64 + test);
        actor.recentButtons = 0;
        actor.buttons = 0;
        animations[motion[test]].modelId = test == 1 ? 6 : 0;
        actor.updateAction(&actor);
        assert(actor.events == events[test] && actor.animation == motion[test]);
        assert(actor.phase == 1 && !(actor.stateFlags & 8) && (actor.stateFlags & 2));
        assert(std::fabs(actor.wall.jumpDirection - direction[test]) < 1e-4f);
        assert(actor.wall.jumpSpeed == (test == 1 ? 15.5f * 0.935f : 7.0f * 0.99f));
        actor.stateFlags |= 0x200;
        actor.updateAction(&actor);
        assert(actor.movement.y == 7 && eventFrame == events[test]->frame);
        actor.flags |= AnimationEnded;
        if (test == 1) {
            actor.flags |= ActorLanded;
            actor.landingPosition.y = 150;
        }
        actor.updateAction(&actor);
        assert(actor.action == (test == 1 ? 16 : 28));
        if (test == 1)
            assert(actor.stagePosition.y == 150 && actor.animation == 135);
        animations[motion[test]].modelId = 0;
    }
    for (bool air : {false, true}) {
        enterWall();
        actor.cameraSlot = &view;
        actor.recentButtons = ButtonA;
        actor.updateAction(&actor);
        actor.updateAction(&actor);
        actor.lighting.frame = 32;
        if (air)
            actor.stateFlags |= 0x200;
        actor.recentButtons = actor.buttons = ButtonX;
        actor.updateAction(&actor);
        assert(actor.action == (air ? 54 : 18));
        if (air)
            assert(actor.postAction == advanceFall && actor.fallDelay == -1);
    }

    setupFall();
    target = {};
    target.category = 1600;
    target.radius = 15;
    target.health = 1;
    target.stateFlags = 0x400;
    target.position.z = -100;
    competitor = target;
    competitor.position.z = 10;
    actorBodyCount = 2;
    bodies[0] = &competitor;
    bodies[1] = &target;
    assert(!tryJumpAttack(&actor));
    competitor.combatFlags = 0x4000;
    assert(tryJumpAttack(&actor) && actor.action == 61);
    actorBodyCount = 0;
}

static void checkWallActions()
{
    checkWallCloth();
    checkWallJumps();
    enterWall(Tesshu);
    actor.recentButtons = ButtonB;
    activeSkills[0] = MimicAnimals;
    actor.updateAction(&actor);
    actor.recentButtons = 0;
    assert(actor.wall.state == 20);
    actor.updateAction(&actor);
    assert(actor.animation == 129);
    actor.lighting.frame = 32;
    actor.updateAction(&actor);
    assert(!alerts);
    ++actor.lighting.frame;
    actor.updateAction(&actor);
    assert(alerts == 1 && actor.wall.state == 22);
    actor.flags |= AnimationEnded;
    actor.updateAction(&actor);
    actor.updateAction(&actor);
    assert(actor.wall.state == 0 && actor.animation == 146);

    enterWall();
    Mission room = {};
    room.player = &actor;
    mission = &room;
    currentArea = 60;
    actor.position = {1250, -1750, -2000, 1};
    stageZoneCheck = checkStage7Zone;
    actor.updateAction(&actor);
    assert(actor.flags & ActorInEvent);
    actor.flags &= ~AnimationBlending;
    actor.updateAction(&actor);
    assert(stageEffectFlags == 0x80000001);
    actor.updateAction(&actor);
    assert(!cameraChanges);
    stageEffectFlags = 0;
    actor.updateAction(&actor);
    actor.updateAction(&actor);
    assert(cameraChanges == 1 && cameraRefreshes == 1);
    assert(!actor.wall.state && !(actor.flags & ActorInEvent));
    stageZoneCheck = nullptr;
    currentArea = 0;
    mission = nullptr;

    for (int side : {-1, 1}) {
        enterWall();
        actor.stickHeading = side * pi / 2;
        actor.stickSpeed = 4;
        actor.updateAction(&actor);
        assert(actor.animation == (side == -1 ? 149 : 150));
        actor.updateAction(&actor);
        assert(eventFrame == 38 && std::fabs(actor.movement.x + 1.5f * side) < 1e-5f);
        actor.wall.ahead = 0;
        actor.wall.missingFrames = 3;
        actor.updateAction(&actor);
        assert(actor.cameraMode == (side == -1 ? 23 : 22));
        actor.wall.edgeDelay = 10;
        actor.updateAction(&actor);
        assert(actor.wall.state == (side == -1 ? 3 : 4));
        actor.recentButtons = ButtonY;
        actor.updateAction(&actor);
        assert(actor.itemMotion.animation == (side == -1 ? 151 : 152));
        assert(actor.itemMotion.side == (side == -1 ? 2 : 1));
        assert(actor.itemMotion.resumeAction == 63 && actor.itemMotion.resumeState == 2);
        actor.recentButtons = 0;
        actor.stickHeading = -actor.stickHeading;
        actor.updateAction(&actor);
        assert(!actor.wall.edgeDelay && actor.wall.state == (side == -1 ? 2 : 1));
    }
    assert(itemRequests == 2);
    enterWall();
    actor.buttons = 0;
    actor.updateAction(&actor);
    assert(actor.phase == 3);
    for (int i = 0; i < 14; ++i)
        actor.updateAction(&actor);
    assert(actor.action == 3 && !actor.cameraMode && actor.lighting.rotation.y == 0.1f);
}
