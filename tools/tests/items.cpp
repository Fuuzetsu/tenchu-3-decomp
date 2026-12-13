#include "actor_events.h"
#include "block_pool.h"
#include "body_list.h"
#include "controller.h"
#include "effect_render.h"
#include "item_manager.h"
#include "screen.h"
#include "settings.h"
#include "terrain.h"
#include "test_view.h"
#include "view.h"
#include <cassert>

unsigned gameFlags, stageSignals, repeatButtons[2];
static int online, host, layout, lastSound, roll, sounds;
static Actor actor;
static Vec4 triangle[3];
static bool traceHit;
static float floorHeight;

int onlineSessionActive() { return online; }
int isSessionHost() { return host; }
int useDefaultRegionLayout() { return layout; }
int randomBelow(int limit) { return roll % limit; }
void playActorSound(unsigned short sound, CollisionBody *source)
{
    assert(source == &actor);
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
        assert(itemRegionValue == (layout ? 0xdf20u : 0x4be0u));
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
}
