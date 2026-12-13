#include "actor_events.h"
#include "block_pool.h"
#include "body_list.h"
#include "controller.h"
#include "draw_packets.h"
#include "effect_render.h"
#include "item_manager.h"
#include "item_hook.h"
#include "effect_playback.h"
#include "item_actions.h"
#include "enemy.h"
#include "model.h"
#include "model_draw.h"
#include "model_motion.h"
#include "screen.h"
#include "settings.h"
#include "terrain.h"
#include "test_view.h"
#include "test_vectors.h"
#include "replay_effects.h"
#include "wind.h"
#include "camera_control.h"
#include "explosion.h"
#include "view.h"
#include <cassert>
#include <initializer_list>

unsigned gameFlags, stageSignals, repeatButtons[2];
static int online, host, layout, lastSound, roll, sounds;
static Actor actor, pinTarget;
static float jointFourY;
static Vec4 pinJoints[12];
static Vec4 triangle[3];
static bool traceHit;
static CollisionResult placementFloor;
static float floorHeight;

int onlineSessionActive() { return online; }
int isSessionHost() { return host; }
int useDefaultRegionLayout() { return layout; }
int randomBelow(int limit) { return roll % limit; }
void playActorSound(unsigned short sound, CollisionBody *source)
{
    assert(source == &actor || source->category >= ItemCodeBase);
    lastSound = sound;
    ++sounds;
}

float terrainHeight(const Vec4 *) { return floorHeight; }
int terrainTriangle(const Vec4 *, Vec4 *a, Vec4 *b, Vec4 *c)
{
    *a = triangle[0];
    *b = triangle[1];
    *c = triangle[2];
    return 1;
}

int traceBodyFiltered(CollisionBody *, const Vec4 *step, CollisionResult *hit,
                      unsigned mask, unsigned flags, int strict)
{
    if (mask == 0x20000 && (step->y == 50 || step->y == 70)) {
        assert(!flags && !strict && !step->x && !step->z);
        *hit = placementFloor;
        return hit->count;
    }
    if (mask == 0x40000) {
        assert(!step->x && step->y == -40 && !step->z && !step->w && !flags && !strict);
        return traceHit;
    }
    if (mask == 0x60000) {
        assert(!step->x && step->y == 1000 && !step->z && !step->w && !flags && !strict);
        *hit = placementFloor;
        return hit->count;
    }
    assert(!step->x && step->y == 300 && !step->z && !step->w);
    assert(mask == 0x20000 && !flags && !strict);
    if (traceHit) {
        hit->count = 1;
        hit->point = {20, 12, 250, 1};
        hit->face.a = triangle[0];
        hit->face.b = triangle[1];
        hit->face.c = triangle[2];
    }
    return traceHit;
}

ApiMatrix *apiIdentity(ApiMatrix *matrix)
{
    static_cast<Matrix4 &>(*matrix) = identity;
    return matrix;
}
void drawTrailStrip(int, unsigned) { assert(false); }
template <> void drawTextureQuad<InverseSourceAlpha>(int, unsigned) { assert(false); }

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
}

static void finish()
{
    stageSignals = EndStage;
    tick();
    tick();
    stageSignals = gameFlags = 0;
    assert(!itemManager && !itemShadows && taskCount == 2);
}

static Task *calls[64];
static int numCalls;
static void visit(void *data)
{
    assert(numCalls < 64);
    calls[numCalls++] = (Task *)data;
}
static void retire(void *data)
{
    visit(data);
    releaseWorldItem((Task *)data);
}

static void checkSlots()
{
    for (int mode = 0; mode < 3; ++mode) {
        online = mode != 0;
        host = mode == 1;
        layout = mode != 0;
        auto *manager = startItemManager();
        assert(manager && manager->update == (mode == 2 ? updateRemoteItemManager : updateItemManager));
        assert(manager->alternate == drawItemManager && manager->group == 17);
        assert(itemDefinitions[5].legacyOffset == (layout ? 0xdf20u : 0x4be0u));
        assert(manager->available == manager->slots && !manager->count && taskCount == 4);
        WorldItem *list[64];
        CompoundBody parent = {};
        for (int i = 0; i < 64; ++i) {
            auto *item = static_cast<WorldItem *>(allocateWorldItem(visit, i & 1 ? nullptr : visit, i ? 0 : KeepItem));
            assert(item == &manager->slots[i] && !item->owner && item->phase == 0);
            list[i] = item;
            if (i == 1) {
                item->category = ItemCodeBase + 8;
                item->compound = &parent;
                parent.parts[0] = parent.parts[3] = item;
            }
            if (i == 59)
                assert(!(list[1]->flags & RetireItem) && parent.parts[0] == list[1]);
            if (i >= 60)
                assert((list[i-59]->flags & RetireItem) && !parent.parts[0] && !parent.parts[3]);
        }
        assert(manager->count == 64 && !manager->available && !allocateWorldItem(visit, nullptr, 0));
        assert(list[5]->flags & RetireItem);
        assert(manager->last == list[0] && manager->first == list[63]);
        numCalls = 0;
        tick();
        assert(numCalls == (mode == 2 ? 0 : 64));
        for (int i = 0; i < numCalls; ++i)
            assert(calls[i] == list[i]);
        numCalls = 0;
        tick(1);
        assert(numCalls == 32);
        for (int i = 0; i < numCalls; ++i)
            assert(calls[i] == list[2*i]);
        for (int i = 0; i < 17; ++i)
            assert(trackWorldItem(list[i]) == (i+1) % 16);
        assert(!(list[0]->flags & ItemInRing) && (list[16]->flags & ItemInRing));
        untrackWorldItem(list[0], 1);
        assert(manager->ring[1] == list[16]);
        untrackWorldItem(list[16], 1);
        assert(!manager->ring[1] && !(list[16]->flags & ItemInRing));
        releaseWorldItem(list[8]);
        assert(list[9]->next == list[7] && list[7]->prev == list[9]);
        assert(allocateWorldItem(visit, nullptr, 7) == list[8] && manager->first == list[8]);
        for (auto *item : list)
            item->update = retire;
        stageSignals = EndStage;
        numCalls = 0;
        tick();
        if (mode == 2) {
            assert(!numCalls && itemManager == manager && manager->phase == 1);
            for (auto *item : list)
                releaseWorldItem(item);
        } else {
            assert(!itemManager && numCalls == 64);
        }
        finish();
    }
    online = host = 0;
}

static void checkShadows()
{
    assert(!itemShadowSpace());
    startItemManager();
    assert(itemShadows && itemShadows->priority == 22000 && itemShadowSpace());
    WorldItem item = {};
    item.position = {1, 2, 300, 1};
    initItemShadow(&item.shadow, &item.position, 2);
    assert(item.shadow.center.y == 2 && item.shadow.scale == 2 && !item.shadow.ready);
    item.lighting.cameraDistanceSquared = 1499;
    assert(!projectItemShadow(&item) && !reuseItemShadow(&item));
    item.lighting.cameraDistanceSquared = 1500;
    for (unsigned flag = 0x800; flag <= 0x8000; flag *= 16) {
        item.flags = flag;
        assert(!projectItemShadow(&item) && !reuseItemShadow(&item));
    }
    item.flags = 0;
    triangle[0] = {0, 0, 0, 1};
    triangle[1] = {10, 8, 20, 1};
    triangle[2] = {5, 6, 15, 1};
    traceHit = true;
    assert(projectItemShadow(&item));
    // The third vertex replaces the previous maximum on both axes.
    assert(item.shadow.ready && item.shadow.riseX == 6 && item.shadow.riseZ == 2);
    assert(item.shadow.center.x == 20 && item.shadow.center.y == 12 && item.shadow.center.z == 250);
    for (int i = 1; i < 24; ++i)
        assert(reuseItemShadow(&item));
    assert(!itemShadowSpace() && !reuseItemShadow(&item) && !projectItemShadow(&item));
    gameFlags = SplitScreen;
    secondViewMatrix.rows[3].z = 5;
    tick(1);
    assert(!itemShadows->count && itemShadowSpace());
    for (int view = 0; view < 2; ++view) {
        assert(effectCount[view] == 24);
        for (int i = 0; i < 24; ++i) {
            auto *p = EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[i];
            assert(p[0].bits == 46 && p[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
            assert(p[2].scalar == 250 + 5 * view && p[3].bits == 2);
            for (int j = 0; j < 4; ++j) {
                auto *v = p + 22 + j*6;
                assert(v[0].scalar == (j % 2 ? 25 : 15));
                assert(v[1].scalar == (j % 2 ? -14 : 2));
                assert(v[2].scalar == (j / 2 ? 255 : 245));
                assert(v[3].bits == 0xff000000);
                assert(v[4].scalar * 256 == (j % 2 ? 143.5f : 128.5f));
                assert(v[5].scalar * 256 == (j / 2 ? 47.5f : 32.5f));
            }
        }
    }
    secondViewMatrix = identity;
    gameFlags = 0;
    traceHit = false;
    floorHeight = 303;
    assert(!projectItemShadow(&item));
    floorHeight = 302;
    triangle[1] = {0, 8, 10, 1};
    triangle[2] = {0, 4, 1, 1};
    assert(projectItemShadow(&item));
    assert(item.shadow.riseX == 0 && item.shadow.riseZ == 20 && item.shadow.center.y == 302);
    tick();
    assert(effectCount[0] == 1 && !effectCount[1] && !itemShadows->count);
    triangle[2].y = 5;
    assert(!projectItemShadow(&item) && !reuseItemShadow(&item));
    finish();
}

static void checkSounds()
{
    assert(!itemEffectActive() && !itemAlertSoundActive() && !playItemAlert(&actor, 0));
    assert(!playItemSound(&actor, 12, 7, 60));
    auto *manager = startItemManager();
    setItemEffect(3, &actor);
    assert(itemEffectActive() == 3 && manager->timedSource == &actor);
    assert(playItemSound(&actor, 12, 7, 60));
    assert(!playItemSound(&actor, 14, 7, 60) && lastSound == 12);
    assert(manager->soundDelay[7] == 60);
    stageActors.alertLevel = 2;
    roll = 0;
    assert(playItemAlert(&actor, 0) && lastSound == 0xd8f && manager->soundDelay[4] == 40);
    gameFlags = Timing50Hz;
    roll = 2;
    assert(playItemAlert(&actor, -1) && lastSound == 0xd91 && manager->soundDelay[5] == 83);
    assert(!playItemAlert(&actor, 0) && !playItemAlert(&actor, 1) && sounds == 3);
    assert(itemAlertSoundActive() == 0x8000);
    tick(1);
    assert(itemEffectActive() == 3 && !manager->frame);
    for (int i = 1; i <= 40; ++i) {
        tick();
        assert(itemEffectActive() == (i < 3 ? 3-i : 0));
        assert(manager->frame == i && manager->contactIndex == i);
        assert(itemAlertSoundActive() && manager->soundDelay[4] == 40-i);
        assert(staggerItemContact(&actor, 2, 3) == (i+1)%4);
        assert(actor.shape == ((i+1)%4 ? 0 : 3));
    }
    stageActors.alertLevel = 1;
    tick();
    assert(!itemAlertSoundActive() && manager->flags == 2);
    roll = 1;
    assert(playItemAlert(&actor, 0) && lastSound == 0xd90 && manager->soundDelay[4] == 83);
    finish();
}

static CollisionBody *obstructed;
static int seenChecks, releases, layerChecks, actions, afterActions, draws, bounds, advances;
static bool falling, active = true;
static Camera views[2];
Camera *primaryCamera = views, *secondaryCamera = views + 1;
unsigned missionFlags;

int canSeeObject(Actor *observer, CollisionBody *item)
{
    assert(observer == &actor);
    ++seenChecks;
    return item != obstructed;
}
void releaseLegacyModel(ModelLighting *model)
{
    assert(model->renderFlags & 0x400);
    ++releases;
}
int enemyAreaLayer(const Vec4 *, int layer) { ++layerChecks; return layer + 1; }
int inFallZone(const Vec4 *, int layer) { assert(layer); return falling; }
signed char areaIsActive(const Vec4 *, int *) { return active; }
int advanceModelAnimation(ModelLighting *) { return ++advances; }
void updateModelBounds(ModelLighting *) { ++bounds; }
int drawModel(ModelLighting *, int mode)
{
    assert((mode == 0x1002 || mode == 0x1000) && bounds == draws + 1);
    return ++draws;
}
float randomUnit() { return 0.0f; }
void attachModel(ModelLighting *item, ModelLighting *parent, int joint, int mode)
{
    assert(!mode && (parent || !joint));
    item->parentJoint = joint;
    item->parent = parent;
}
void jointPosition(Vec4 *position, ModelLighting *model, int joint)
{
    if (model == &pinTarget.lighting) {
        assert(joint >= 8 && joint < 12);
        *position = pinJoints[joint];
        return;
    }
    if (joint == 1) {
        assert(model == &actor.lighting);
        *position = {77, 88, 99, 1};
        return;
    }
    if (joint == 4) {
        assert(model == &actor.lighting);
        *position = {0, jointFourY, 0, 1};
        return;
    }
    if (joint == 20 || joint == 17) {
        assert(model == &actor.lighting);
        *position = {3, 4, 0, 1};
        return;
    }
    assert(model == &actor.lighting && (joint == 7 || joint == 9));
    *position = {11, 12, 13, joint == 7 ? 1.0f : 0.0f};
}

static void checkNotice()
{
    WorldItem items[31] = {};
    CollisionBody **list = nullptr;
    Vec4 point = {};
    assert(!collectNoticeableItems(&list, &actor, 640000) && !list);
    for (int i = 0; i < 31; ++i) {
        items[i].position = {0, 0, -801, 1};
        assert(registerNoticeableItem(&items[i]) == -1);
    }
    assert(noticeableItemCount == 30 && actorBodyCount == 30);
    items[0].position.z = -800;
    assert(collectNoticeableItems(&list, &actor, 640000) == 1);
    assert(list[0] == &items[0] && list[0]->queryDistanceSquared == 640000);
    assert(!facingObject(&actor, nullptr, 1));
    assert(!facingObject(&actor, list[0], 0));
    assert(findNearbyObject(&point, &actor) && point.z == -800 && seenChecks == 1);
    items[1].position = {0, 150, -1, 1};
    items[2].position.z = 2;
    items[3].position.z = -100;
    items[4].position.z = -50;
    items[5].position.z = -75;
    obstructed = &items[4];
    assert(findNearbyObject(&point, &actor) && point.z == -75 && seenChecks == 5);
    items[1].position.y = 149;
    items[4].position.z = -200;
    items[5].position.z = -300;
    items[3].position.z = -301;
    assert(findNearbyObject(&point, &actor) && point.y == 149 && seenChecks == 7);
    actor.unknown542 = 1;
    assert(!findNearbyObject(&point, &actor) && seenChecks == 7);
    actor.unknown542 = 0;
    obstructed = nullptr;
    unregisterNoticeableItem(&items[0]);
    assert(noticeableItems[0] == &items[1] && noticeableItems[28] == &items[29]);
    assert(noticeableItems[29] == &items[29] && noticeableItemCount == 29);
    for (int i = 1; i < 30; ++i)
        unregisterActor(&items[i]);
    resetNoticeableItems();
    assert(!noticeableItemCount && !actorBodyCount);
    for (auto &entry : noticeableItems)
        entry = nullptr;
}

static void act(void *) { ++actions; }
static void after(void *) { assert(actions == afterActions + 1); ++afterActions; }
static WorldItem *makeItem(int id, unsigned flags = 0)
{
    auto *item = static_cast<WorldItem *>(allocateWorldItem(updateWorldItem, drawWorldItem, 0));
    assert(item);
    item->lighting.position = {10, 20, 30, 0};
    initWorldItem(item, &item->lighting.position, ItemCodeBase + id, flags);
    assert(item->position.w == 1 && item->position.z == 30 && item->joint == 7);
    assert(item->radius == 5 && item->height == -10 && item->impactTime == 160);
    assert(item->bodyType == 2 && !item->shape && item->postAction == emptyTask);
    setItemAction(item, act);
    item->postAction = after;
    return item;
}

static void checkLifetime()
{
    auto *manager = startItemManager();
    CompoundBody parent = {};
    auto *component = makeItem(8);
    component->compound = &parent;
    component->part = 2;
    parent.parts[2] = component;
    auto *first = makeItem(5);
    first->alternateRingIndex = trackWorldItem(first);
    auto *second = makeItem(23);
    second->ringIndex = trackWorldItem(second);
    auto *bait = makeItem(12, SkipItemModelRelease);
    registerWorldItem(bait);
    registerWorldItem(bait);
    assert(bait->serial && actorBodyCount == 1);
    makeItemNoticeable(bait);
    makeItemNoticeable(bait);
    assert(actorBodyCount == 2 && noticeableItemCount == 1);
    auto *attached = makeItem(1, SkipItemModelRelease | ItemAttached);
    auto *hook = makeItem(2);
    auto *low = makeItem(9);
    low->lighting.position.y = 200;
    setItemOwnerAction(low, 48);
    assert(low->ownerAction == 48);
    falling = true;
    tick();
    assert(actions == 6 && afterActions == 6 && layerChecks == 4);
    assert(!(hook->flags & FallenItem) && !attached->areaLayer && first->areaLayer == 1);
    assert(low->update == shutdownWorldItem && !low->alternate && low->phase == 1);
    falling = false;
    retireWorldItem(attached);
    assert(!attached->bodyType && !attached->shape);
    tick();
    assert(manager->count == 6 && releases == 1 && actions == 7);
    assert(!parent.parts[2] && !manager->ring[1] && !manager->ring[2]);
    assert(bait->flags == ItemNoticeable && !noticeableItemCount && !actorBodyCount);
    tick();
    assert(manager->count == 1 && manager->first == hook && releases == 5);
    stageSignals = EndStage;
    tick();
    assert(itemManager == manager && manager->phase == 1 && hook->phase == 1);
    finish();
    assert(releases == 6);
}

static void checkAttachments()
{
    assert(!nextActiveMarker(nullptr));
    auto *manager = startItemManager();
    WorldItem *items[60];
    ModelLighting other = {};
    actor.lighting.modelId = 45;
    other.modelId = 46;
    for (int i = 0; i < 60; ++i) {
        auto *item = items[i] = makeItem(i, ActiveItem | ItemAttached);
        item->owner = &actor;
        item->lighting.parent = i % 2 ? &other : &actor.lighting;
    }
    WorldItem *previous = nullptr;
    for (int id : {13, 49, 50, 51, 52}) {
        previous = nextActiveMarker(previous);
        assert(previous == items[id]);
    }
    assert(!nextActiveMarker(previous));
    items[53]->flags |= 0x100000;
    assert(nextActiveMarker(previous) == items[53]);
    items[53]->flags &= ~ActiveItem;
    assert(!nextActiveMarker(previous));
    dropAttachedBait(nullptr);
    dropAttachedBait(&other);
    auto *bait = items[12];
    assert(bait->lighting.parent == &actor.lighting);
    dropAttachedBait(&actor.lighting);
    assert(!bait->lighting.parent && !(bait->flags & ItemAttached));
    assert(bait->action == updateDroppedItem && !bait->timer && bait->heading == 1.8849558f);
    assert(bait->position.x == 11 && bait->lighting.position.z == 13);
    placeWorldItem(bait, &actor.position);
    assert(bait->action == updatePlacedItem && !bait->position.x && !bait->lighting.position.z);
    assert(bait->bodyType == 2 && (bait->flags & ActiveItem) && actorBodyCount == 1);
    unregisterWorldItem(bait);
    removeAttachedItems(&actor.lighting);
    assert(items[0]->flags & RetireItem);
    assert(!(items[1]->flags & RetireItem));
    removeItemsByModel(46);
    removeItemsByCode(ItemCodeBase + 51);
    for (int i = 0; i < 60; ++i) {
        bool removed = i <= 7 || (i >= 9 && i <= 14 && i != 12) ||
                       i == 25 || i == 26 || i == 30 || i == 41 || i == 42 ||
                       i == 46 || i == 48 || i == 51 || i == 58 || i == 59;
        assert(bool(items[i]->flags & RetireItem) == removed);
        assert(items[i]->bodyType == (removed ? 0 : 2));
        releaseWorldItem(items[i]);
    }
    assert(!manager->count && !actorBodyCount);
    finish();
}

static void checkItemViews()
{
    WorldItem item = {};
    for (int mode = 0; mode < 3; ++mode) {
        missionFlags = mode == 1;
        gameFlags = mode == 2 ? SplitScreen : 0;
        float limit = mode == 0 ? 2500 : mode == 1 ? 1000 : 3000;
        float height = mode == 0 ? 1500 : mode == 1 ? 700 : 2800;
        item.lighting.position = {limit, height, 0, 1};
        assert(!worldItemVisible(&item) && (item.flags & ItemCulled));
        item.lighting.position.x -= 1;
        assert(worldItemVisible(&item) && !(item.flags & ItemCulled));
        item.lighting.position.y += 1;
        assert(!worldItemVisible(&item) && !(item.flags & ItemCulled));
    }
    views[1].eye = {5000, -10000, 0, 1};
    item.lighting.position = {5000, 0, 0, 1};
    assert(worldItemVisible(&item));
    active = false;
    assert(!worldItemVisible(&item) && (item.flags & ItemCulled));
    active = true;
    drawWorldItem(&item);
    assert(!draws);
    item.category = ItemCodeBase + 49;
    for (int hz : {60, 50}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        item.owner = &actor;
        item.flags |= ItemAttached;
        int before = draws;
        for (int i = 1; i <= 6*hz; ++i) {
            drawWorldKey(&item);
            assert(draws == before + i);
            assert(item.flashTime == i % (hz*3));
            float light = item.flashTime ? 128 : 255;
            auto &scale = item.lighting.lightScale;
            assert(scale.x == light && scale.y == light && scale.z == light);
        }
    }
    gameFlags = 0;
    drawWorldItem(&item);
    assert(draws == 661 && advances == draws);
}

LegacyModel legacyItems[72];
LegacyModel::LegacyModel() {}
LegacyModel::~LegacyModel() {}
static JointPose poses[72];
static int meshId, modelInitializations, rootResets, bindings;

void initSharedModel(ModelLighting *model, const int *offset, unsigned variant, LegacyModel *mesh, int mode)
{
    assert(!offset && !mode && !variant);
    meshId = mesh - legacyItems;
    assert(meshId >= 0 && meshId < 72);
    *model = {};
    model->joints = poses + meshId;
    model->joints->current = identity;
    ++modelInitializations;
}

void initBaseMotion(ModelLighting *model, unsigned offset)
{
    assert(!offset && model->unknown166 == 30);
}
void resetJointWorld(ModelLighting *) { ++rootResets; }
void setJointMatrices(ModelLighting *) { ++bindings; }
void attachmentMatrix(Matrix4 *matrix, ModelLighting *parent, int joint, int mode)
{
    if (parent == &pinTarget.lighting) {
        assert(joint == 10 && !mode);
        *matrix = identity;
        matrix->rows[3] = pinJoints[joint];
        return;
    }
    assert(parent == &actor.lighting && joint == 11 && !mode);
    *matrix = identity;
}
ApiMatrix *apiTranslation(ApiMatrix *out, float x, float y, float z)
{
    apiIdentity(out);
    out->rows[3] = {x, y, z, 1};
    return out;
}

static void checkSpawn()
{
    auto *manager = startItemManager();
    actor.action = 32;
    actor.rotation.y = 2;
    actor.areaLayer = 5;
    actor.cameraSlot = &secondaryCamera;
    views[1].eye = {7, 8, 9, 0};
    for (int id = 0; id < 60; ++id) {
        bool keep = id == 0 || id == 2 || id == 17 || id == 20 || (id >= 49 && id <= 52);
        for (int mode = 0; mode <= 11; ++mode) {
            auto *item = spawnItem(&actor, id, mode);
            bool revival = id == 22 && mode == 0;
            bool released = mode == 3 || mode == 10;
            bool dropped = mode == 5 || mode == 7;
            assert(item && item->category == ItemCodeBase + id && item->ownerAction == 32);
            assert(item->spawnMode == mode && item->owner == &actor && !item->phase);
            assert(item->flags == unsigned(keep || revival));
            assert(item->update == (revival ? setupRevivalItem : setupWorldItem));
            assert(item->update == item->alternate);
            int before = modelInitializations;
            item->update(item);
            assert(meshId == (revival ? 66 : id) && modelInitializations == before + 1);
            assert(item->update == updateWorldItem && !item->phase && item->postAction == emptyTask);
            assert(item->alternate == (id == 49 ? drawWorldKey : drawWorldItem));
            assert(item->lighting.viewDetail[0] == 128 && item->lighting.viewDetail[1] == 128);
            assert(item->areaLayer == (mode == 10 || revival ? 0 : 5));
            bool noShadow = id == 8 || id == 15 || id == 22 || id == 30;
            assert(bool(item->flags & NoItemShadow) == noShadow);
            if (dropped) {
                assert(item->action == updateDroppedItem && item->position.x == 11 && item->position.w == 1);
            } else {
                assert(item->action == itemDefinitions[id].actions[released ? ItemReleased : ItemHeld]);
            }
            if (mode == 3)
                assert(item->position.x == 7 && item->lighting.position.z == 9 && item->lighting.position.w == 1);
            if (revival)
                assert(item->rotation.y == 2 && item->lighting.rotation.y == 2);
            if (id == 30) {
                auto *blade = static_cast<WorldItem *>(manager->first);
                assert(manager->count == 2 && blade->parentItem == item && !blade->flags);
                releaseWorldItem(blade);
            }
            releaseWorldItem(item);
        }
    }
    assert(!manager->count && manager->riceColor == 12);
    const float reds[] = {44, 46, 6, 29, 48};
    for (int n = 13; n <= 100; ++n) {
        auto *item = spawnItem(&actor, 13, 0);
        item->update(item);
        assert(manager->riceColor == n % 100 && item->lighting.lightScale.x == reds[n%5]);
        releaseWorldItem(item);
    }
    auto *variant = spawnItemVariant(nullptr, 5, 10, 6);
    assert(variant->variant == 6 && variant->ownerAction == -1);
    variant->update(variant);
    assert(variant->action == throwShuriken);
    variant->owner = &actor;
    variant->phase = 2;
    variant->flags |= ItemAttached;
    releaseHeldItem(variant);
    assert(variant->action == throwShuriken && !variant->phase && !(variant->flags & ItemAttached));
    releaseWorldItem(variant);
    finish();
}

static void checkPinwheel()
{
    auto *manager = startItemManager();
    auto *base = spawnItem(&actor, 30, 0);
    base->update(base);
    auto *blade = static_cast<WorldItem *>(manager->first);
    base->lighting.parent = &actor.lighting;
    base->lighting.parentJoint = 7;
    blade->update(blade);
    assert(meshId == 60 && blade->parentItem == base && blade->action == drawHeldBlade);
    assert(blade->spin == blade->targetSpin && blade->spin < 0);
    blade->spinTime = 0;
    roll = 19;
    blade->update(blade);
    assert(blade->spinTime == 59 && blade->targetSpin == 0 && blade->phase == 1);
    for (int i = 0; i < 55; ++i)
        blade->update(blade);
    assert(!blade->spin && blade->spinTime < 59);
    blade->targetSpin = -0.1f;
    int time = blade->spinTime;
    blade->update(blade);
    assert(blade->spinTime == time && blade->spin < 0);
    base->lighting.parent = nullptr;
    blade->alternate(blade);
    assert(blade->action == drawFreeBlade && !blade->phase);
    base->lighting.position = {16, 17, 18, 1};
    blade->update(blade);
    assert(rootResets == 1 && blade->position.x == 16 && blade->lighting.transform.rows[3].z == 18);
    base->lighting.parent = &actor.lighting;
    base->lighting.parentJoint = 11;
    base->lighting.joints->current.rows[3].y = 30;
    blade->update(blade);
    assert(blade->action == drawAttachedBlade && bindings == 1);
    assert(blade->lighting.joints->current.rows[3].y == 30);
    base->flags |= ItemCulled;
    blade->alternate(blade);
    assert(bindings == 1);
    retireWorldItem(base);
    tick();
    assert(blade->update == shutdownWorldItem && blade->phase == 1);
    tick();
    assert(!manager->count);
    finish();
}

SpritePacket *spriteBuffer;
ApiVector4::ApiVector4(float a, float b, float c, float d)
{
    x = a; y = b; z = c; w = d;
}
void drawSolidStrip(int, unsigned) { assert(false); }

static void checkMotionTrail()
{
    MotionTrail trail = {};
    Vec4 a = {1, 2, 3, 1}, b = {4, 5, 6, 1};
    Vec4 start = {10, 20, 30, 240}, end = {18, 28, 38, 0};
    initMotionTrail(&trail, &a, &b, &start, &end);
    resetEffectQueue();
    drawMotionTrail(&trail, &identity);
    assert(trail.frame == 1 && !effectCount[0]);
    Matrix4 pose = identity;
    gameFlags = SplitScreen;
    for (int frame = 1; frame <= 12; ++frame) {
        pose.rows[3].x = (float)frame;
        resetEffectQueue();
        drawMotionTrail(&trail, &pose);
        int count = frame < 8 ? frame : 8;
        assert(trail.frame == frame+1);
        for (int view = 0; view < 2; ++view) {
            auto *words = EFFECT_WORDS(view);
            assert(effectCount[view] == 1 && words[0].bits == 22u + 8*count);
            assert(words[1].bits == EFFECT_ADDRESS(drawSolidStrip));
            assert(words[words[0].bits-1].bits == 2u*count);
            for (int i = 0; i < count; ++i) {
                auto *edge = words + 21 + 8*i;
                assert(edge[0].scalar == 1+frame-i && edge[1].scalar == -2);
                assert(edge[4].scalar == 4+frame-i && edge[5].scalar == -5);
                assert(edge[3].bits == edge[7].bits);
                if (count == 8) {
                    unsigned alpha = 240 - 30*i;
                    assert(edge[3].bits == ((alpha << 24) | ((30+i) << 16) | ((20+i) << 8) | (10+i)));
                }
            }
        }
    }
    gameFlags = GamePaused;
    resetEffectQueue();
    drawMotionTrail(&trail, &identity);
    assert(trail.frame == 13 && effectCount[0] == 1 && !effectCount[1]);
    gameFlags = 0;
}

#include "item_behavior.cpp"

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    initView();
    firstViewMatrix = secondViewMatrix = firstProjection = secondProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    secondProjection = firstProjection;
    checkSlots();
    checkShadows();
    checkSounds();
    initBodyLists();
    checkNotice();
    checkLifetime();
    checkAttachments();
    checkItemViews();
    checkSpawn();
    checkPinwheel();
    checkMotionTrail();
    checkBehavior();
    releaseBodyLists();
}
