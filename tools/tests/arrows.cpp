#include "actor_events.h"
#include "attachment.h"
#include "block_pool.h"
#include "body_list.h"
#include "camera_control.h"
#include "enemy.h"
#include "fire_effect.h"
#include "item_actions.h"
#include "model_draw.h"
#include "model_motion.h"
#include "replay_effects.h"
#include "screen.h"
#include "terrain.h"
#include "weapon_effects.h"
#include "test_view.h"
#include "test_vectors.h"
#include <initializer_list>

ModelResource modelResources[ModelResourceCount];
unsigned renderFrame, displayFlags;
int enemyShutdown;
Matrix4 boundsTransform;

static WeaponMaster pool;
static Actor actor, target;
static JointPose actorJoints[34], targetJoints[34], arrowJoint;
static FireEffect flame;
static int draws, sound, bursts, lightsSeen, shakes, noises, wall, terrain;
static Vec4 traceStart, traceDelta;

float randomUnit() { return 0.5f; }
float itemPower(Actor *owner) { assert(owner == &actor); return 1; }
void initBaseMotion(ModelLighting *model, unsigned offset)
{
    assert(!offset);
    model->joints = &arrowJoint;
    model->jointCount = 1;
}
void attachModel(ModelLighting *model, ModelLighting *parent, int joint, int mode)
{
    model->parent = parent;
    model->parentJoint = joint;
    model->attachmentMode = mode;
}
void setBoundsTransform(const Matrix4 *basis) { boundsTransform = *basis; }
void updateModelBounds(ModelLighting *) {}
int drawModel(ModelLighting *, int mode) { assert(mode == 0x1002); return ++draws; }
void playActorSound(unsigned short id, CollisionBody *) { sound = id; }
void createItemLight(Vec4 *) { ++lightsSeen; }
void shakeCamera(int player, int index, int type, const Vec4 *)
{
    assert(player == -1 && index == 1 && !type);
    ++shakes;
}
void recordNoise(const Vec4 *, float range) { assert(range == 6250000); ++noises; }
void createFireBurst(Vec4 *) { ++bursts; }
FireEffect *createFireEffect(const Vec4 *point)
{
    flame = {};
    flame.position = point;
    return &flame;
}
void stopFireEffect(FireEffect *effect) { assert(effect == &flame); flame.stop = 1; }

int traceStageLine(CollisionBody *body, const Vec4 *step, CollisionResult *, unsigned mask, unsigned flags)
{
    assert(mask == 0x60000 && !flags);
    traceStart = body->position;
    traceDelta = *step;
    return wall;
}
int terrainTriangleSide(const Vec4 *, Vec4 *, Vec4 *, Vec4 *, int *side)
{
    *side = terrain;
    return terrain != 0;
}

static WeaponEffect *prepare(int preset, bool attached)
{
    assert(!actorBodyCount && !pool.effects[0].active);
    pool = {};
    actor = {};
    target = {};
    actor.position = {50, 0, 10, 1};
    actor.lighting.joints = actorJoints;
    target.lighting.joints = targetJoints;
    actor.lighting.jointCount = target.lighting.jointCount = 34;
    for (int i = 0; i < 34; ++i) {
        actorJoints[i].world = targetJoints[i].world = identity;
        actorJoints[i].world.rows[3] = {float(i), 0, 10, 1};
        targetJoints[i].world.rows[3] = {float(i) * 10, 0, 10, 1};
    }
    weaponMaster = &pool;
    enemyShutdown = wall = terrain = draws = sound = bursts = lightsSeen = shakes = noises = 0;
    auto *effect = allocateWeaponEffect(preset, 7, attached ? &actor.lighting : nullptr, &actor);
    assert(effect == &pool.effects[0] && effect->active);
    return effect;
}

static void advance(WeaponEffect *effect)
{
    assert(effect->active);
    effect->update(effect);
}

static void fireArrows()
{
    for (bool contact : {false, true}) {
        WeaponEffect *effect = prepare(25, contact);
        assert(effect->update == initFlyingEffect && flame.position == &effect->position);
        advance(effect);
        assert(effect->update == updateFireArrow && !effect->parent);
        assert(effect->model.position.x == (contact ? 7 : 50) && effect->velocity.z == -20);
        advance(effect);
        assert(!actorBodyCount && effect->timer == -1);
        if (contact)
            effect->contact = &target;
        else
            wall = 1;
        advance(effect);
        assert(actorBodyCount == 1 && effect->update == burstFireArrow && flame.stop);
        if (!contact) {
            assert(!bursts && !effect->alternate && !effect->phase);
            advance(effect);
        }
        assert(bursts == 1 && shakes == 1 && noises == 1 && sound == 28);
        assert(effect->shape == 3 && effect->radius == 30 && effect->timer == 7);
        assert((pool.gusts[0].flags & 1) && pool.gusts[0].strength == 10);
        for (int i = 0; i < 9; ++i)
            advance(effect);
        assert(!actorBodyCount && effect->update == cancelWeaponEffect);
        advance(effect);
        assert(!effect->active);
    }
}

static WeaponEffect *releaseArrow(int preset = 23, bool aimed = true)
{
    auto *arrow = prepare(preset, true);
    arrow->flags = 2;
    arrow->target = {7, 0, 1010, 1};
    advance(arrow);
    assert(arrow->phase == 2 && arrow->model.parent == &actor.lighting && arrow->joint == 7);
    advance(arrow);
    assert(arrow->model.position.x == 7 && arrow->update == updateLooseEffect);
    actor.lighting.renderFlags = aimed ? 0x20000000 : 0x40000000;
    advance(arrow);
    assert(!actor.lighting.renderFlags && !arrow->parent && !arrow->phase);
    assert(arrow->update == updateArrow && arrow->timer == 3 && arrow->damage == 10);
    assert(arrow->velocity.z == (aimed ? 20 : -20));
    assert(arrow->velocity.y == (aimed ? -2 : -1.25f));
    for (int i = 0; i < 4; ++i) {
        advance(arrow);
        assert(!actorBodyCount && !sound && !arrow->phase);
    }
    advance(arrow);
    assert(actorBodyCount == 1 && sound == 3004 && arrow->phase == 1);
    return arrow;
}

static void checkFade(WeaponEffect *arrow)
{
    assert(arrow->timer == 10);
    for (int i = 0; i < 12; ++i)
        advance(arrow);
    assert(arrow->timer == 30 && arrow->model.lightScale.w == 128);
    float light = 128;
    for (int i = 0; i < 31; ++i) {
        advance(arrow);
        light *= 0.68f;
        assert(arrow->model.lightScale.w == light);
    }
    advance(arrow);
    assert(arrow->active && arrow->update == cancelWeaponEffect);
    advance(arrow);
    assert(!arrow->active && !actorBodyCount);
}

static void followTarget()
{
    for (bool oldest : {false, true}) {
        auto *arrow = releaseArrow();
        arrow->contact = &target;
        // Joint 21 uses the world matrix directly, so the test inverse only sees translation.
        arrow->position = {209, 0, 10, 1};
        advance(arrow);
        assert(!actorBodyCount && arrow->update == updateEmbeddedArrow);
        assert(!arrow->embeddingIndex && pool.embeddingCount == 1 && sound == 17);
        assert(arrow->model.parentJoint == 21 && arrow->jointDistanceSquared == 1);
        assert(arrow->parent == &target.lighting && arrow->timer == 180);
        advance(arrow);
        assert(arrow->timer == 179 && !arrow->phase);
        float x = arrow->model.transform.rows[3].x;
        targetJoints[21].world.rows[3].x += 10;
        target.lighting.renderFlags = 0x200;
        int shown = draws;
        advance(arrow);
        assert(draws == shown && arrow->model.transform.rows[3].x == x + 10);
        target.lighting.renderFlags = 0;
        if (oldest) {
            pool.embeddingCount = 4;
            advance(arrow);
            assert(!arrow->phase);
            ++pool.embeddingCount;
        } else {
            while (arrow->timer > 0)
                advance(arrow);
            assert(!arrow->phase);
        }
        advance(arrow);
        assert(arrow->phase == 1);
        checkFade(arrow);
    }
}

static void impact()
{
    for (int mode : {0, 1, 2, 3}) {
        auto *arrow = releaseArrow(26, false);
        switch (mode) {
        case 0: wall = 1; break;
        case 1: terrain = 2; break;
        case 2:
            arrow->source = &target;
            arrow->contactType = 1;
            break;
        case 3:
            target.category = 10000;
            arrow->contact = &target;
        }
        advance(arrow);
        assert(arrow->phase == 2 && lightsSeen == 1);
        assert(sound == (mode == 0 ? 19 : mode == 1 ? 18 : 3004));
        assert(actorBodyCount == (mode == 2));
        if (mode == 2)
            assert(!arrow->shape && !arrow->bodyType);
        checkFade(arrow);
    }
}

static void traceAndCancel()
{
    auto *arrow = prepare(23, true);
    arrow->model.transform = identity;
    arrow->model.position = {8, 0, 10, 1};
    arrow->velocity = {2, 0, 3, 1};
    terrain = 1;
    assert(!traceFlyingModel(arrow, 1));
    assert(traceStart.x == 3 && traceDelta.x == 5 && traceDelta.z == 7.5f);
    assert(arrow->position.x == 8 && arrow->position.z == traceStart.z + traceDelta.z);
    arrow->model.position.y = 110;
    assert(traceFlyingModel(arrow, 1));
    assert(arrow->position.x == traceStart.x && !sound);
    assert(!findContactJoint(arrow));
    arrow->contact = &target;
    arrow->position = {-920, 0, 10, 1};
    assert(!findContactJoint(arrow));
    arrow->position.x = 75;
    assert(findContactJoint(arrow) == 8);
    target.lighting.renderFlags = 0x400;
    drawFlyingModel(arrow);
    assert(!draws && arrow->update == cancelWeaponEffect);
    advance(arrow);

    arrow = releaseArrow();
    enemyShutdown = 1;
    advance(arrow);
    assert(arrow->update == cancelWeaponEffect && actorBodyCount == 1);
    advance(arrow);
    assert(!actorBodyCount && !arrow->active);
}

int main()
{
    static unsigned char models[300000];
    modelResources[94].model = (Model *)models;
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initView();
    initBodyLists();
    fireArrows();
    followTarget();
    impact();
    traceAndCancel();
    releaseBodyLists();
}
