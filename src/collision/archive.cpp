#include "stage_collision.h"
#include "block_pool.h"
#include "linkage.h"
#include "resource.h"

struct CollisionHeader {
    short groupCount, reserved;
    unsigned table, groups, root, leaves;
    float minX, minY, minZ, maxX, maxY, maxZ;
};

DATA_SECTION short collisionLoadState = 0;
DATA_SECTION short collisionStage = 0;
DATA_SECTION signed char collisionReady = 0;
DATA_SECTION void *collisionData = 0;
DATA_SECTION short collisionGroupCount = 0;
DATA_SECTION unsigned *collisionGroups = 0;
DATA_SECTION Vec4 collisionMin = {};
DATA_SECTION Vec4 collisionMax = {};
DATA_SECTION CollisionNode *collisionRoot = 0;
DATA_SECTION unsigned short *collisionLeaves = 0;

DATA_SECTION int collisionOffsets[31] = {
    0x000000, 0x0411d0, 0x0a4b70, 0x0d93a0, 0x145e20, 0x1d8740,
    0x244d90, 0x2b75f0, 0x2ea5f0, 0x34ae00, 0x375fc0, 0x383c60,
    0x386af0, 0x3b0380, 0x3b4370, 0x3bc0c0, 0x3c50b0, 0x3d83f0,
    0x402860, 0x000000, 0x375fc0, 0x383c60, 0x386af0, 0x3b0380,
    0x3b4370, 0x3bc0c0, 0x40f790, 0x000000, 0x4106d0, 0x42c600,
    0x478fc0,
};

DATA_SECTION int collisionSizes[31] = {
    0x0411d0, 0x0639a0, 0x034830, 0x06ca80, 0x092920, 0x06c650,
    0x072860, 0x033000, 0x060810, 0x02b1c0, 0x00dca0, 0x002e90,
    0x029890, 0x003ff0, 0x007d50, 0x008ff0, 0x013340, 0x02a470,
    0x00cf30, 0x0411d0, 0x00dca0, 0x002e90, 0x029890, 0x003ff0,
    0x007d50, 0x008ff0, 0x000f40, 0x0411d0, 0x01bf30, 0x04c9c0,
    0x0495b0,
};

void beginCollisionLoad(short stage)
{
    collisionLoadState = 0;
    collisionStage = stage;
}

void releaseCollision()
{
    if (collisionData)
        resourcePool.release(&collisionData);
    collisionData = 0;
}

#define RELOCATE(field, type) (field) = (type *)((unsigned long)(field) + (unsigned long)collisionData)

int loadCollision()
{
    int i;
    int ready = 0;
    CollisionHeader *file = 0;
    switch (collisionLoadState) {
    case 0:
        resourcePool.allocate(&collisionData, collisionSizes[collisionStage]);
        ++collisionLoadState;
        // fall through
    case 1:
        collisionReady = 0;
        if (readResource("\\STG\\BOH.BIN;1", collisionData, collisionOffsets[collisionStage],
                         collisionSizes[collisionStage], &collisionReady) > 0)
            ++collisionLoadState;
        break;
    case 2:
        if (collisionReady) {
            file = (CollisionHeader *)collisionData;
            collisionGroupCount = file->groupCount;
            collisionGroups = (unsigned *)((char *)collisionData + file->table);
            for (i = 0; i < collisionGroupCount; ++i)
                collisionGroups[i] += (unsigned long)collisionData;
            collisionRoot = 0;
            collisionLeaves = 0;
            ++collisionLoadState;
        }
        break;
    case 3:
        file = (CollisionHeader *)collisionData;
        if (file->root) {
            int count = 0;
            CollisionNode *stack[32];
            CollisionNode *node;
            collisionRoot = (CollisionNode *)((char *)collisionData + file->root);
            collisionLeaves = (unsigned short *)((char *)collisionData + file->leaves);
            collisionMin.x = file->minX;
            collisionMin.y = file->minY;
            collisionMin.z = file->minZ;
            collisionMin.w = 1.0f;
            collisionMax.x = file->maxX;
            collisionMax.y = file->maxY;
            collisionMax.z = file->maxZ;
            collisionMax.w = 1.0f;
            node = collisionRoot;
            while (1) {
                if (node->flags & LeftIsLeaf) {
                    RELOCATE(node->leftList, unsigned short);
                } else {
                    RELOCATE(node->left, CollisionNode);
                    stack[count] = node->left;
                    ++count;
                }
                if (node->flags & RightIsLeaf) {
                    RELOCATE(node->rightList, unsigned short);
                } else {
                    RELOCATE(node->right, CollisionNode);
                    node = node->right;
                    continue;
                }
                if (count) {
                    --count;
                    node = stack[count];
                } else {
                    break;
                }
            }
            ++collisionLoadState;
        } else {
            ++collisionLoadState;
        }
        break;
    case 4:
        ready = 1;
    }
    return ready;
}
