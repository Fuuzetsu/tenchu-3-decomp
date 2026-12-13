#include "attachment.h"
#include "cut_lights.h"
#include "cut_commands.h"
#include "effect_render.h"
#include "mission_event.h"
#include "model_motion.h"
#include "model_render.h"
#include "screen.h"
#include "special_damage.h"
#include "tracked_effects.h"
#include "view.h"
#include <cassert>
#include <cmath>

void setTestPositionActive(bool active);
extern float roll;
extern int effectRoll, online;
static Actor owner;
static EquipmentAttachment item;
static JointPose joints[34];
static Vec4 value;

static void command(int type)
{
    assert(taskCount == 2);
    stageCutCommands[9](&owner, &value, 12, type);
}

static void tick(int alternate = 0)
{
    resetEffectQueue();
    clearDynamicLights();
    runTasks(alternate);
}

static const EffectWord *packet(int n, int view = 0)
{
    assert(unsigned(n) < effectCount[view]);
    return EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[n];
}

static void finish()
{
    stageSignals = EndStage;
    missionFlags = 0;
    tick();
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
    missionFlags = SceneRunning;
}

static void checkJointLights()
{
    for (int i = 0; i <= 4; ++i) {
        joints[12].world.rows[3].x = 12;
        command(i);
        assert(taskCount == 4);
        auto *glow = static_cast<SphereGlow *>(taskHead->next);
        auto *light = static_cast<JointLight *>(glow->next);
        assert(light->joint == 12 && light->glow == glow && glow->source == &light->center);
        assert(glow->radius == (i == 1 ? 20 : i == 4 ? 30 : 5));
        assert(glow->alpha == (i == 2 ? 16 : 32));
        joints[12].world.rows[3].x = 33;
        tick();
        assert(effectCount[0] == 4 && glow->center.x == 12 && light->center.x == 33);
        tick();
        assert(glow->center.x == 33);
        if (i == 2) {
            for (int frame = 3; frame <= 15; ++frame)
                tick();
            assert(glow->radius == 305 && !glow->stop);
            tick();
        } else {
            for (int frame = 3; frame <= 51; ++frame)
                tick();
            assert(glow->radius == (i <= 1 ? 20 : 30));
            ++eventCut;
            tick();
        }
        assert(glow->stop);
        finish();
    }
    // An interrupted BellF leaves its child active. End the stage before
    // the source position in the released task can be read again.
    command(2);
    auto *glow = static_cast<SphereGlow *>(taskHead->next);
    ++eventCut;
    tick();
    assert(!glow->stop && !(glow->next->taskFlags & TaskActive));
    finish();
    joints[12].world.rows[3].x = 12;
}

static void checkHealing()
{
    for (int variant = 0; variant < 2; ++variant) {
        value.x = 126.75f;
        command(variant ? 11 : 8);
        auto *lights = static_cast<HealingLights *>(taskHead->next);
        assert(lights->color == (variant ? 0x201040 : 0x404840));
        assert(lights->time == 126);
        tick();
        assert(taskCount == 11 && !effectCount[0]);
        for (int i = 0; i < 8; ++i) {
            assert(lights->glow[i]->radius == 60);
            assert(lights->center[i].x == healingJoints[i]);
        }
        for (int time = 125; time > 0; --time) {
            tick();
            assert(effectCount[0] == 32 && lights->time == time - 1);
            if (time == 66 || time == 60)
                assert(lights->alpha == 20);
            if (time == 59)
                assert(lights->alpha == 19);
            if (time == 57)
                assert(lights->alpha == 20);
            if (time == 1)
                assert(!lights->alpha);
            assert(lights->glow[7]->alpha == lights->alpha);
        }
        tick();
        assert(lights->glow[0]->stop && lights->glow[7]->stop);
        finish();
    }
}

static void checkFadeAndFuse()
{
    value = {246.75f, 6.5f, 3, 0};
    command(6);
    tick();
    assert(modelFade == 246 && (owner.lighting.flags & 0x40000));
    tick();
    assert(modelFade == 252);
    tick();
    assert(modelFade == 255);
    ++eventCut;
    tick();
    assert(!(owner.lighting.flags & 0x40000));
    finish();
    command(7);
    auto *fuse = static_cast<Fuse *>(taskHead->next->next);
    assert(fuse->owner == &owner.lighting && fuse->source->x == 258.75f);
    joints[12].world.rows[3].x += 2;
    tick();
    assert(fuse->source->x == 260.75f && fuse->trail[0][0].z == 203);
    ++eventCut;
    tick();
    assert(!fuse->life && !effectCount[0]);
    finish();
    joints[12].world.rows[3].x = 12;
}

static void checkAttachments();

void checkCutLights()
{
    Camera front = {}, back = {};
    front.eye = {0, 0, 0, 1};
    front.target = {0, 0, 200, 1};
    back = front;
    auto *savedFront = primaryCamera, *savedBack = secondaryCamera;
    primaryCamera = &front;
    secondaryCamera = &back;
    float savedUnit = roll;
    int savedRoll = effectRoll;
    short savedCut = eventCut;
    gameFlags = stageSignals = 0;
    missionFlags = SceneRunning;
    assert(!online);
    setTestPositionActive(true);
    roll = 0.5f;
    effectRoll = -1;
    owner.lighting.joints = joints;
    owner.attachment = &item;
    for (int i = 0; i < 34; ++i) {
        joints[i].world = identity;
        joints[i].world.rows[3] = {float(i), 10, 200, 1};
    }
    command(14);
    checkJointLights();
    checkHealing();
    checkFadeAndFuse();
    checkAttachments();
    setTestPositionActive(false);
    primaryCamera = savedFront;
    secondaryCamera = savedBack;
    missionFlags = gameFlags = 0;
    eventCut = savedCut;
    roll = savedUnit;
    effectRoll = savedRoll;
}

static void checkAttachments()
{
    item.trailIndex = 0;
    item.trail[7][0] = {0, 10, 200, 1};
    item.trail[7][1] = {100, 10, 200, 1};
    command(5);
    auto *glow = static_cast<SphereGlow *>(taskHead->next);
    assert(glow->center.x == 100 && glow->radius == 10);
    tick();
    assert(effectCount[0] == 17 && glow->radius == 14);
    assert(packet(4)[1].bits == EFFECT_ADDRESS(subtractOverlayQuad));
    // Wand particles use the origin for visibility. Move only the clipping plane.
    float savedZ = firstProjection.rows[3].z;
    firstProjection.rows[3].z = 0.01f;
    tick(1);
    assert(effectCount[0] == 14 && glow->radius == 14);
    assert(packet(4)[1].bits == EFFECT_ADDRESS(subtractTextureQuad));
    assert(packet(4)[25].bits == 0x60ffffff && packet(4)[22].scalar == 68);
    for (int frame = 2; frame <= 60; ++frame) {
        tick();
        assert(effectCount[0] == 4u + 13 * (frame <= 48) + 10 * (frame <= 39));
    }
    assert(glow->radius == 202 && glow->alpha == 128);
    tick();
    assert(glow->stop);
    finish();
    firstProjection.rows[3].z = savedZ;

    // AyaSpk reads trailIndex - 1 without wrapping.
    item.trailIndex = 1;
    item.trail[0][1] = {92, 10, 200, 1};
    command(9);
    tick();
    assert(effectCount[0] == 40 && packet(0)[190].bits == 7);
    assert(packet(0)[22].scalar == 22 && packet(0)[22 + 6 * 24 + 12].scalar == 92);
    assert(packet(10)[22 + 6 * 24 + 12].scalar == 9);
    assert(packet(0)[25].bits == 0x50602020 && packet(20)[25].bits == 0x026e80b2);
    assert(packet(20)[214].bits == 8);
    for (int frame = 2; frame <= 6; ++frame)
        tick();
    assert(packet(0)[25].bits == 0x32602020 && packet(0)[37].bits == 0x2d602020);
    ++eventCut;
    tick();
    assert(!effectCount[0]);
    finish();

    for (int type = 10; type <= 12; type += 2) {
        command(type);
        auto *lightning = static_cast<SpecialDamage *>(taskHead->next);
        assert(lightning->scale == (type == 10 ? 5 : 3));
        tick();
        assert(effectCount[0] == 57);
        finish();
    }

    gameFlags = SplitScreen;
    item.trailIndex = 0;
    command(13);
    tick();
    for (int view = 0; view < 2; ++view) {
        assert(effectCount[view] == 26);
        auto *first = packet(0, view);
        assert(first[25].bits == 0x01802020 && first[18].scalar == 13.5f);
        assert(packet(19, view)[18].scalar == 10);
        assert(packet(20, view)[24].bits == 0x70802020 && packet(20, view)[77].bits == 7);
        assert(packet(23, view)[25].bits == 0x04802020 && packet(23, view)[214].bits == 8);
    }
    for (int frame = 2; frame <= 62; ++frame)
        tick();
    assert(packet(0)[25].bits == 0x10802020);
    ++eventCut;
    tick();
    assert(!effectCount[0] && !effectCount[1]);
    finish();
}
