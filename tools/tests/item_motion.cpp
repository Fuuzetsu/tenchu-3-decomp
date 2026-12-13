#include "item_actions.h"
#include "player_camera.h"
#include "replay_effects.h"
#include "stage_collision.h"
#include "stage_maps.h"
#include "terrain.h"
#include "test_vectors.h"
#include "view.h"
#include <initializer_list>

float heightMapSpacing = 10;
static Actor owner;
static WorldItem item;
static Camera camera, *cameraSlot = &camera;
static PlayerCamera binding;
static Vec4 corners[4], lastSample, traceDelta;
static bool hasQuad, aimHit;
static float height;
static int heightQueries, sound, flash, hits;
static CollisionResult contact;
static StageTriangle face;
static StageHit list[16];

static bool closeTo(float x, float y) { return absoluteValue(x - y) < 0.0001f; }
static void check(const Vec4 &p, float x, float y, float z)
{
    assert(closeTo(p.x, x) && closeTo(p.y, y) && closeTo(p.z, z));
}

float terrainHeight(const Vec4 *p)
{
    ++heightQueries;
    lastSample = *p;
    return height;
}
int terrainQuad(const Vec4 *, Vec4 *out)
{
    if (!hasQuad)
        return 0;
    for (int i = 0; i < 4; ++i)
        out[i] = corners[i];
    return 1;
}
int traceBodyFiltered(CollisionBody *body, const Vec4 *delta, CollisionResult *result,
                      unsigned mask, unsigned flags, int strict)
{
    assert(body == &item && mask == 0x60000 && !flags && !strict);
    check(body->position, camera.target.x, camera.target.y, camera.target.z);
    traceDelta = *delta;
    if (aimHit) {
        result->count = 1;
        result->point = {0, 30, 40, 1};
    }
    return aimHit;
}
int collectStageHits(CollisionBody *body, const Vec4 *step, CollisionResult *hit, unsigned mask,
                     unsigned flags, StageHit *out, int capacity, int *count)
{
    assert(body == &item && mask == 0x60000 && !flags && capacity == 16);
    traceDelta = *step;
    *hit = contact;
    for (int i = 0; i < hits; ++i)
        out[i] = list[i];
    *count = hits;
    return contact.count || hits;
}
void shutdownWorldItem(void *) { assert(false); }
int playItemSound(CollisionBody *body, unsigned short id, short channel, short delay)
{
    assert(body == &item && id == 18 && channel == 3 && delay == 10);
    return ++sound;
}
void createItemLight(Vec4 *position)
{
    assert(position == &item.position && sound == ++flash);
}

static void checkAim()
{
    Vec4 out = {};
    item.position = {3, 4, 5, 1};
    item.owner = &owner;
    owner.cameraSlot = &cameraSlot;
    owner.playerIndex = 1;
    playerCameras[1] = &binding;
    camera.eye = {0, 0, 0, 1};
    camera.target = {0, 6, 8, 1};
    aimThrownItem(&item, &out, 0);
    check(out, 0, 0, -1);
    owner.buttons = WhiteButton;
    aimThrownItem(&item, &out, 0);
    Vec4 target = {-3, 1196, 1595, 0};
    normalizeXYZ(&target);
    check(out, target.x, target.y, target.z);
    item.spawnMode = 1;
    aimThrownItem(&item, &out, 0);
    check(out, 0, 0, -1);
    item.spawnMode = 0;
    height = 100;
    assert(!traceItemAim(&item, &out, 25));
    check(out, 0, 24, 32);
    check(traceDelta, 0, 18, 24);
    assert(heightQueries == 3);
    check(item.position, 3, 4, 5);
    height = 18;
    assert(traceItemAim(&item, &out, 1000));
    check(out, 0, 18, 24);
    assert(heightQueries == 5);
    aimHit = true;
    assert(traceItemAim(&item, &out, 1000));
    check(out, 0, 30, 40);
    check(item.position, 3, 4, 5);
    aimPinwheel(&item, &out, 0);
    check(out, 0, 0, -1);
    binding.flags = LockView;
    aimPinwheel(&item, &out, 0);
    target = {-3, 26, 35, 0};
    normalizeXYZ(&target);
    check(out, target.x, target.y, target.z);
    assert(!out.w);
    check(item.position, 3, 4, 5);
    assert(!itemShuttingDown(&item) && itemPower(nullptr) == 1 && itemPower(&owner) == 1);
    item.update = shutdownWorldItem;
    owner.statusFlags = 0x40;
    assert(itemShuttingDown(&item) && itemPower(&owner) == 1.5f);
    item.surfaceNormal = {-1, 0, 0, 0};
    out = {0, 1, 0, 0};
    assert(!turnItemFromSurface(&item, &out));
    check(out, 0, 1, 0);
    out = {1, 0, 0, 0};
    assert(turnItemFromSurface(&item, &out) == 1);
    check(out, -1, 0, 0);
    playItemFlash(&item, &item.position);
    assert(flash == 1);
    for (int i = 0; i < 30; ++i)
        assert(itemPulse(i) == itemPulse(i + 30) && itemPulse(i) == sineDegrees(i*12));
}

static void cell(float a, float b, float c, float d)
{
    hasQuad = true;
    corners[0] = {0, a, 10, 1};
    corners[1] = {10, b, 10, 1};
    corners[2] = {0, c, 0, 1};
    corners[3] = {10, d, 0, 1};
}

static void checkEdges()
{
    Vec4 point = {5, 10, 5, 1}, edge = {}, normal = {};
    float y;
    assert(!terrainEdges(&point, &edge, &normal, 3));
    check(edge, 5, 10, 5);
    assert(!checkItemFloor(&point, &y) && y == 10);
    cell(0, 20, 0, 20);
    assert(terrainEdges(&point, &edge, &normal, 3) == (EdgeX | InsideEdgeX));
    check(normal, 1, 0, 0);
    assert(!terrainEdges(&point, &edge, &normal, EdgeZ));
    cell(20, 0, 20, 0);
    assert(terrainEdges(&point, &edge, &normal, 3) == (EdgeX | InsideEdgeX));
    check(normal, -1, 0, 0);
    cell(0, 0, 20, 20);
    assert(terrainEdges(&point, &edge, &normal, 3) == (EdgeZ | InsideEdgeZ));
    check(normal, 0, 0, -1);
    cell(20, 20, 0, 0);
    assert(terrainEdges(&point, &edge, &normal, 3) == (EdgeZ | InsideEdgeZ));
    check(normal, 0, 0, 1);
    cell(0, 20, 20, 40);
    assert(terrainEdges(&point, &edge, &normal, 3) == 15);
    check(normal, 0.7071068f, 0, -0.7071068f);
    assert(!checkItemFloor(&point, &y) && y == point.y);
    height = 9;
    cell(0, 17.2f, 0, 17.2f);
    assert(terrainEdges(&point, &edge, &normal, 3) == (EdgeX | InsideEdgeX));
    assert(checkItemFloor(&point, &y) && y == height);
    cell(0, 17.21f, 0, 17.21f);
    assert(!checkItemFloor(&point, &y));
    hasQuad = false;
}

static void checkStep()
{
    Vec4 step = {6, 2, -8, 1}, out = {};
    item.position = {1, 2, 3, 1};
    item.radius = 5;
    height = 5;
    assert(!traceItemStep(&item, &step, &out));
    check(out, 7, 4, -5);
    height = 4;
    assert(traceItemStep(&item, &step, &out));
    check(out, 1, 2, 3);
    check(lastSample, 7, 4, -5);
    hits = 2;
    list[0].distance = 5;
    list[1].distance = 4;
    list[1].point = {4, 3, 2, 1};
    assert(traceItemStep(&item, &step, &out));
    check(out, 4, 3, 2);
    contact.count = 1;
    contact.point = {10, 11, 12, 1};
    assert(traceItemStep(&item, &step, &out));
    check(out, 10, 11, 12);
    contact = {};
    hits = 0;
}

static void checkStageContacts()
{
    Vec4 step = {6, 2, -8, 1}, out = {}, normal = {2, 3, 4, 0};
    item.position = {0, 0, 0, 1};
    item.flags = 0x60040;
    auto move = [&]() {
        item.position.y = 0;
        return moveWorldItem(&item, &step, &out, &normal, 10, &item.lowFlags);
    };
    assert(!move());
    check(item.position, 0, -10, 0);
    check(traceDelta, 6, 12, -8);
    check(out, 6, 2, -8);
    check(normal, 2, 3, 4);
    assert(item.flags == 0x60040 && out.w == 1);
    contact.count = 1;
    contact.point = {1, 40, 3, 1};
    contact.face.flags = 0x420000;
    contact.face.normal = {0, -1, 0, 0};
    item.flags = 0x40000;
    assert(move() == ItemHitFloor && item.flags == 0x20000);
    check(out, 6, 30, -8);
    check(normal, 2, 3, 4);
    contact.face.normal = {1, 0, 0, 0};
    hits = 1;
    list[0].distance = 1;
    list[0].triangle = nullptr; // The steep direct contact must skip the list.
    assert(move() == ItemHitFloor);
    check(normal, 1, 0, 0);
    hits = 0;
    contact.face.flags = 0x440000;
    contact.face.normal = {0, 1, 0, 0};
    assert(move() == ItemHitCeiling && (item.flags & 0x40000));
    check(out, 6, -10, -8);
    contact.face.normal = {-1, 0, 0, 0};
    contact.distance = 12;
    assert(move() == ItemHitWall);
    check(out, 3, 2, -8);
    check(normal, -1, 0, 0);
    contact = {};
    unsigned wall = 0x40000;
    __builtin_memcpy(&face.a.w, &wall, sizeof(wall));
    face.b.y = face.c.z = 1;
    for (int i = 0; i < 16; ++i) {
        list[i].triangle = &face;
        list[i].distance = 4 - i/5;
    }
    hits = 16;
    assert(move() == ItemHitWall);
    check(out, -8, 2, -8);
    check(normal, -1, 0, 0);
    hits = 0;
    cell(3, 3, 3, 3);
    height = 3;
    assert(move() == ItemHitFloor);
    check(out, 6, -7, -8);
    hasQuad = false;
}

static void checkSweeps()
{
    Vec4 step = {}, out = {}, normal = {};
    auto move = [&](float x, float z) {
        item.position = {5, 20, 5, 1};
        if (item.radius) {
            item.position.x -= x / 2;
            item.position.z -= z / 2;
        }
        step = {x, 0, z, 0};
        return moveWorldItem(&item, &step, &out, &normal, 0, &item.lowFlags);
    };
    item.radius = 1;
    for (int sign : {-1, 1}) {
        float a = sign < 0 ? 0 : 20, b = 20-a;
        cell(a, b, a, b);
        assert(move(sign*2, 0) == ItemHitWall);
        check(out, 5-sign, 20, 5);
        check(normal, -sign, 0, 0);
        cell(b, b, a, a);
        assert(move(0, sign*2) == ItemHitWall);
        check(out, 5, 20, 5-sign);
        check(normal, 0, 0, -sign);
    }
    item.radius = 0;
    for (int sign : {-1, 1}) {
        cell(20, 20, 0, 0);
        assert(move(sign*2, 0) == ItemHitWall);
        check(out, 5, 20, 5);
        cell(0, 20, 0, 20);
        assert(move(0, sign*2) == ItemHitFloor);
        check(out, 5, 20, 5);
    }
}

int main()
{
    checkAim();
    checkEdges();
    checkStep();
    checkStageContacts();
    checkSweeps();
}
