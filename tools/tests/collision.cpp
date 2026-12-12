#include "stage_collision.h"
#include "block_pool.h"
#include "resource.h"
#include "test_vectors.h"
#include <cstdio>
#include <cstring>
#include <cstdint>

static CollisionWork work;
SpritePacket *spriteBuffer = (SpritePacket *)&work;
alignas(16) static unsigned char memory[1024 * 1024];
static unsigned char bitmap[sizeof(memory) / 256 / 8];
static Allocation records[16];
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

static void verifyArchive()
{
    assert(fread(archive, 1, sizeof(archive), stdin) == sizeof(archive));
    assert(fgetc(stdin) == EOF);
    int blocks = 0, end = 0, groups = 0, triangles = 0, degenerate = 0;
    for (int stage = 0; stage < 31; ++stage) {
        load(stage);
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
                CollisionFace face;
                getTriangleFace(&face, &t);
                assert(face.flags == word(&t.a.w) && !memcmp(&t.normal, &face.storedNormal, sizeof(Vec4)));
                assert(dotXYZ(&face.normal, &face.storedNormal) < -0.999f);
            }
        }
        assert(cursor == unsigned(size));
        releaseCollision();
    }
    assert(end == sizeof(archive) && blocks == 23 && groups == 3067);
    assert(triangles == 59143 && degenerate == 11);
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
    resourcePool.init(memory, sizeof(memory), bitmap, 256, records, 16);
    checkGeometry();
    checkTree();
    memset(archive, 0, sizeof(archive));
    if (argc > 1)
        verifyArchive();
}
