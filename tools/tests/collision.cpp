#include "stage_collision.h"
#include "block_pool.h"
#include "resource.h"
#include "test_vectors.h"
#include <cstdio>
#include <cstring>
#include <cstdint>

void checkProps();
void checkBambooDisc();
void checkDoorMotion();
void checkDoorDisc(int stage);

static CollisionWork work;
SpritePacket *spriteBuffer = (SpritePacket *)&work;
alignas(16) static unsigned char memory[1024 * 1024];
static unsigned char bitmap[sizeof(memory) / 256 / 8];
static Allocation records[128];
static unsigned char archive[4990320];
static int slot, reads;
static signed char *completion;

int readResource(const char *path, void *dest, int offset, int size, signed char *ready)
{
    assert(!strcmp(path, "\\STG\\BOH.BIN;1") && dest == memory && !*ready);
    assert(offset == collisionOffsets[slot] && size == collisionSizes[slot]);
    assert(offset >= 0 && size > 0 && offset + size <= int(sizeof(archive)));
    if (++reads == 1)
        return 0;
    assert(reads == 2);
    memcpy(dest, archive + offset, size);
    completion = ready;
    return 1;
}

static void load(int stage)
{
    slot = stage;
    reads = 0;
    beginCollisionLoad(stage);
    assert(!loadCollision() && reads == 1);
    assert(!loadCollision() && reads == 2);
    assert(!loadCollision());
    *completion = 1;
    assert(!loadCollision() && !collisionRoot && !collisionLeaves);
    assert(!loadCollision());
    assert(loadCollision() && loadCollision());
}

static unsigned word(const void *src)
{
    unsigned value;
    memcpy(&value, src, sizeof(value));
    return value;
}

void syncCollisionWork() {}

struct TestGroup {
    CollisionGroup group;
    StageTriangle faces[3];
};

static TestGroup a, b;
static unsigned testGroups[2];
static const unsigned surface = 1 << 18;

static void assignGroup(TestGroup &object, int n)
{
    object = {};
    object.group.count = n;
    object.group.min = {-25, -25, 0, 1};
    object.group.max = {25, 25, 16, 1};
    object.group.sphere = {0, 0, 8, 40};
}

static void plane(StageTriangle &t, float z, unsigned flags)
{
    t.a = {-20, -20, z};
    t.b = {20, -20, z, -z};
    t.c = {0, 20, z, 1};
    t.normal = {0, 0, 1, 0};
    t.sphere = {0, 0, z, 32};
    memcpy(&t.a.w, &flags, sizeof(unsigned));
}

static void checkTrace()
{
    collisionRoot = nullptr;
    collisionGroupCount = 2;
    collisionGroups = testGroups;
    testGroups[0] = (uintptr_t)&a;
    testGroups[1] = (uintptr_t)&b;
    assert(BOH_GROUP(0) == &a.group && BOH_GROUP(1) == &b.group);
    assignGroup(a, 2);
    assignGroup(b, 1);
    plane(a.faces[0], 8, surface);
    plane(a.faces[1], 3, surface | 2);
    plane(b.faces[0], 12, surface | 4);
    CollisionBody body = {};
    body.radius = 2;
    CollisionResult hit = {};
    Vec4 delta = {0, 0, 20, 0};
    assert(traceStageLine(&body, &delta, &hit, surface, 0) == 2);
    assert(hit.triangleIndex == 1 && hit.count && hit.normalCount);
    assert(hit.point.z == 3 && hit.distance == 4 && hit.normalDistance == 4);
    assert(hit.face.flags == (surface | 2) && hit.normalFace.flags == hit.face.flags);
    assert(testBodyContacts(&body, &delta, &hit, surface, 0) == 3);
    assert(traceStageLine(&body, &delta, &hit, surface, 2) == 2 && hit.point.z == 8);
    assert(traceStageLine(&body, &delta, &hit, 4, 0) == 1 && hit.point.z == 12);
    assert(!traceStageLine(&body, &delta, &hit, 8, 0) && !hit.count && !hit.normalCount);
    assert(!traceStageLine(&body, &delta, nullptr, surface, surface));
    work.best[0].index = 44;
    assert(traceBody(&body, &delta, &hit, surface, 0) == 2);
    assert(hit.point.z == 3 && !hit.normalCount && hit.triangleIndex == 44);
    assert(traceFirstInGroups(&body, &delta, &hit, surface, 0) == 2 && hit.point.z == 12);
    b.group.flags = GroupDisabled;
    assert(traceFirstInGroups(&body, &delta, &hit, surface, 0) == 1 && hit.point.z == 8);
    Vec4 limited = {0, 0, 4, 0};
    assert(traceBodyStrict(&body, &limited, &hit, surface, 0) && hit.point.z == 3);
    limited.z = 3.999f;
    assert(!traceBodyStrict(&body, &limited, &hit, surface, 0) && !hit.count);
    b.group.flags = 0;
    StageHit list[4] = {};
    int count;
    assert(collectStageHits(&body, &delta, &hit, surface, 0, list, 2, &count) == 3);
    assert(count == 2 && list[0].distance == 9 && list[1].distance == 4 && !list[2].triangle);
    assert(collectStageHitsStrict(&body, &delta, &hit, surface, 0, list, 4, &count) == 3);
    assert(count == 3 && list[2].triangle == b.faces);
    body.position.x = 12;
    assert(traceStageLine(&body, &delta, &hit, surface, 0) && !checkBodyContacts(&body, &delta, &hit, surface, 0));
    body.position.x = 0;
    assert(checkBodyRadius(&body, 6, 0, &hit, surface, 0) == 1);
    assert(hit.count == 1 && body.position.z == -2 && hit.point.z == -2 && hit.distance == 4);
    assert(!checkBodyRadius(&body, 6, 0, &hit, surface, 0));
    assert(!checkBodyRadius(&body, 7, 0, &hit, surface, 2));
    body.position.z = 0;
    plane(a.faces[0], 8, 0);
    assert(!traceStageLine(&body, &delta, &hit, 2, 0));
    assert(traceBody(&body, &delta, &hit, 2, 0) && hit.point.z == 3);
}

// Aim from four units behind a triangle centroid along its stored normal.
// The game starts its plane test one unit further back.
static int checkDiscTrace(const StageTriangle &t)
{
    a.faces[0] = t;
    a.group.min = {-100000, -100000, -100000, 1};
    a.group.max = {100000, 100000, 100000, 1};
    CollisionBody body = {};
    Vec4 center = {(t.a.x + t.b.x + t.c.x) / 3, (t.a.y + t.b.y + t.c.y) / 3,
                   (t.a.z + t.b.z + t.c.z) / 3, 1};
    offsetAlong(&body.position, &center, &t.normal, -4);
    CollisionResult hit;
    Vec4 delta;
    scaleXYZ(&delta, &t.normal, 10);
    int accepted = traceStageLine(&body, &delta, &hit, ~0u, 0);
    float alignment = dotXYZ(&t.normal, &work.direction);
    assert(accepted == (word(&alignment) <= 0x3f800001));
    if (!accepted) {
        assert(word(&alignment) == 0x3f800002);
        // Aim at the same point from a slightly different direction.
        if (t.normal.x * t.normal.x < 0.5f) {
            delta.x += 0.02f;
            body.position.x -= 0.01f;
        } else {
            delta.y += 0.02f;
            body.position.y -= 0.01f;
        }
        assert(traceStageLine(&body, &delta, &hit, ~0u, 0) == 1);
    }
    assert(hit.count && hit.normalCount && hit.triangleIndex == 0);
    assert(distanceXYZ(&center, &hit.point) < 0.05f && distanceXYZ(&center, &hit.normalPoint) < 0.05f);
    assert(hit.distance > 4.95f && hit.distance < 5.05f);
    return !accepted;
}

static void verifyArchive()
{
    assert(fread(archive, 1, sizeof(archive), stdin) == sizeof(archive));
    assert(fgetc(stdin) == EOF);
    int blocks = 0, end = 0, groups = 0, triangles = 0, degenerate = 0, overshoots = 0;
    for (int stage = 0; stage < 31; ++stage) {
        load(stage);
        checkDoorDisc(stage);
        if (stage == 1)
            checkBambooDisc();
        int offset = collisionOffsets[stage], size = collisionSizes[stage];
        auto raw = archive + offset;
        assert(!collisionRoot && !collisionLeaves && word(raw) == unsigned(collisionGroupCount));
        if (offset < end) {
            int alias = stage == 19 || stage == 27 ? 0 : stage - 10;
            assert(offset == collisionOffsets[alias] && size == collisionSizes[alias]);
            releaseCollision();
            continue;
        }
        ++blocks;
        assert(offset == end);
        end += size;
        short groupCount = collisionGroupCount;
        unsigned *table = collisionGroups;
        assignGroup(a, 1);
        unsigned cursor = word(raw + 8);
        for (int i = 0; i < collisionGroupCount; ++i) {
            CollisionGroup *group = BOH_GROUP(i);
            assert(word(raw + 0x30 + i * 4) == cursor);
            assert((unsigned char *)group == memory + cursor);
            cursor += 80 * (1 + group->count);
            assert(cursor <= unsigned(size));
            ++groups;
            auto faces = (StageTriangle *)(group + 1);
            for (int j = 0; j < group->count; ++j) {
                ++triangles;
                StageTriangle t;
                copyTriangle(&t, faces + j);
                Vec4 ab, ac, n;
                subtractVector(&ab, &t.b, &t.a);
                subtractVector(&ac, &t.c, &t.a);
                crossXYZ(&n, &ab, &ac);
                if (!lengthSquaredXYZ(&n)) {
                    ++degenerate;
                    continue;
                }
                collisionGroups = testGroups;
                collisionGroupCount = 1;
                overshoots += checkDiscTrace(t);
                collisionGroups = table;
                collisionGroupCount = groupCount;
                CollisionFace face;
                getTriangleFace(&face, &t);
                float constant = dotXYZ(&t.normal, &t.a) + t.b.w;
                float squared = dotXYZ(&t.normal, &t.normal) - t.c.w;
                assert(constant > -0.01f && constant < 0.01f && squared > -1e-6f && squared < 1e-6f);
                assert(face.flags == word(&t.a.w) && !memcmp(&t.normal, &face.storedNormal, sizeof(Vec4)));
                assert(dotXYZ(&face.normal, &face.storedNormal) < -0.999f);
            }
        }
        assert(cursor == unsigned(size));
        releaseCollision();
    }
    assert(end == sizeof(archive) && blocks == 23 && groups == 3067);
    assert(triangles == 59143 && degenerate == 11 && overshoots == 2);
    printf("31 BOH slots, %d blocks, %d groups, %d triangles (%d degenerate) verified\n",
           blocks, groups, triangles, degenerate);
}

static void checkTree()
{
    // Synthetic nodes use host-width pointers. Disc blocks have no tree.
    unsigned header[] = {1, 0x30, 0x40, 0x100, 0x200};
    memcpy(archive, header, sizeof(header));
    float bounds[] = {-10, -12, -14, 10, 12, 14};
    memcpy(archive + 20, bounds, sizeof(bounds));
    memcpy(archive + 0x30, header + 2, 4);
    auto nodes = (CollisionNode *)(archive + 0x100);
    nodes[0].flags = SplitX;
    nodes[0].left = (CollisionNode *)(0x100 + sizeof(CollisionNode));
    nodes[0].right = (CollisionNode *)(0x100 + 2 * sizeof(CollisionNode));
    for (int i = 1; i <= 2; ++i) {
        nodes[i].flags = SplitY | LeftIsLeaf | RightIsLeaf;
        nodes[i].leftList = (unsigned short *)(uintptr_t)(0x200 + 8 * (i - 1));
        nodes[i].rightList = (unsigned short *)(uintptr_t)(0x204 + 8 * (i - 1));
    }
    load(0);
    assert(collisionMin.z == -14 && collisionMax.y == 12 && collisionMax.w == 1);
    assert(collisionRoot->left == collisionRoot + 1 && collisionRoot->right == collisionRoot + 2);
    assert(collisionLeaves == (unsigned short *)(memory + 0x200));
    for (int i = 1; i <= 2; ++i) {
        assert(collisionRoot[i].leftList == collisionLeaves + 4 * (i - 1));
        assert(collisionRoot[i].rightList == collisionLeaves + 4 * (i - 1) + 2);
    }
    BOH_GROUP(0)->flags = 0xff;
    clearGroupFlags();
    assert(BOH_GROUP(0)->flags == 0xff);
    // The same group occurs in four leaves. The visited bit is
    // truncated on every write, so all four visits reach the face.
    for (int i = 0; i < 4; ++i)
        collisionLeaves[i * 2] = 1;
    assignGroup(a, 1);
    plane(a.faces[0], 3, surface);
    memcpy(BOH_GROUP(0), &a, sizeof(CollisionGroup) + sizeof(StageTriangle));
    CollisionBody body = {};
    body.radius = 2;
    Vec4 delta = {0, 0, 20, 0};
    CollisionResult hit = {};
    assert(traceStageLine(&body, &delta, &hit, surface, 0) == 4);
    assert(hit.distance == 4 && hit.normalCount && !BOH_GROUP(0)->flags);
    assert(traceBody(&body, &delta, &hit, surface, 0) == 4);
    assert(traceFirstInGroups(&body, &delta, &hit, surface, 0) == 1);
    StageHit list[4];
    int count;
    assert(collectStageHits(&body, &delta, &hit, surface, 0, list, 4, &count) == 5);
    assert(count == 4);
    body.position.x = 12;
    // Only the right child overlaps in X. Of its two Y leaves,
    // only the second uses the wider triangle margin.
    assert(collectStageHitsStrict(&body, &delta, &hit, surface, 0, list, 4, &count) == 2);
    assert(count == 1);
    releaseCollision();
}

static void checkGeometry()
{
    CollisionBody body = {};
    body.position = {10, 0, -10, 1};
    body.radius = 2;
    Vec4 delta = {-4, 0, 3, 0};
    sweptBounds(&body, &delta, &work);
    assert(work.min.x == 4 && work.max.x == 12 && work.min.y == -2 && work.max.y == 2);
    assert(work.min.z == -12 && work.max.z == -5);
    work.leftMin = work.rightMin = {-5, -3, -9, 1};
    work.leftMax = work.rightMax = {4, 0, -3, 1};
    assert(leftInBounds() && rightInBounds());
    work.leftMax.x -= 0.01f;
    work.rightMin.y = 2.01f;
    assert(!leftInBounds() && !rightInBounds());
    Vec4 a = {}, b = {10, 0, 0}, c = {0, 10, 0}, n = {0, 0, 1};
    Vec4 p = {3, 2, -5};
    assert(planeDistance(&p, &n, &a, &n) == 5);
    assert(planeDistance(&p, &b, &a, &n) == -1);
    assert(insideTriangle(&p, &n, &c, &b, &a, 0));
    p.y = 7;
    assert(!insideTriangle(&p, &n, &c, &b, &a, 0));
    assert(insideTriangle(&p, &n, &c, &b, &a, -1));
}

int main(int argc, char **)
{
    static_assert(sizeof(StageTriangle) == 80 && sizeof(CollisionGroup) == 80);
    assert((uintptr_t)(memory + sizeof(memory)) <= UINT32_MAX);
    resourcePool.init(memory, sizeof(memory), bitmap, 256, records, 128);
    checkGeometry();
    checkTrace();
    checkTree();
    checkProps();
    checkDoorMotion();
    memset(archive, 0, sizeof(archive));
    if (argc > 1)
        verifyArchive();
}
