#pragma once

#include "collision.h"

struct StageTriangle {
    Vec4 a, b, c;
    Vec4 normal;
    Vec4 sphere;
};

struct CollisionGroup {
    unsigned short count;
    unsigned char flags, type;
    union {
        unsigned short index;
        struct { unsigned char variant, indexHigh; };
    };
    unsigned char unknown06[10];
    Vec4 min, max;
    Vec4 sphere, origin;
    // count StageTriangle records follow.
};

struct CollisionNode {
    float plane;
    union { CollisionNode *left; unsigned short *leftList; };
    union { CollisionNode *right; unsigned short *rightList; };
    unsigned flags;
};

enum CollisionNodeFlags {
    LeftIsLeaf = 1, RightIsLeaf = 2, SplitX = 4, SplitY = 8, SplitZ = 16,
    AxisMask = SplitX | SplitY | SplitZ
};

extern void *collisionData;
extern short collisionGroupCount;
// BOH offsets become 32-bit absolute addresses during loading.
extern unsigned *collisionGroups;
#define BOH_GROUP(i) ((CollisionGroup *)(unsigned long)collisionGroups[i])
extern Vec4 collisionMin, collisionMax;
extern CollisionNode *collisionRoot;
extern unsigned short *collisionLeaves;
extern int collisionOffsets[31], collisionSizes[31];

void beginCollisionLoad(short stage);
void releaseCollision();
int loadCollision();

struct StageHit {
    Vec4 point;
    const StageTriangle *triangle;
    float distance;
    int index;
    unsigned unknown1c;
};

// The draw packet buffer is reused between draws for stage collision.
extern struct SpritePacket *spriteBuffer;
struct CollisionWork {
    unsigned char unknown00[0x130];
    CollisionResult result;
    Vec4 unknown220, unknown230;
    Vec4 planeOrigin, normal, a, b, c;
    Vec4 direction, start, projected, linePoint, normalPoint, sample;
    Vec4 temp, upper, unknown310;
    Vec4 min, max;
    Vec4 nodeMin, nodeMax, leftMin, leftMax, rightMin, rightMax;
    StageTriangle triangle;
    Vec4 minStack[16], maxStack[16];
    Vec4 delta;
    float unknown600, unknown604, unknown608, projection;
    float length;
    unsigned unknown614, unknown618, unknown61c;
    StageHit candidate[2], best[2];
    Vec4 origin;
    unsigned mask, exclude;
    StageHit *list;
    int capacity, count;
    CollisionNode *node, *stack[16];
    unsigned unknown708;
    unsigned short *leaf;
    int lineInside, normalInside;
    float lineDistance, normalDistance;
    const StageTriangle *source;
    int index, lineHits, normalHits;
};

enum { GroupDisabled = 0x10, GroupVisited = 0x1000000 };

void clearGroupFlags();
int groupInBounds(const CollisionGroup *group, const CollisionBody *body, const Vec4 *min, const Vec4 *max);
int groupOnLine(const CollisionGroup *group, const Vec4 *origin, CollisionWork *work, int option);
int leftInBounds();
int rightInBounds();
void sweptBounds(const CollisionBody *body, const Vec4 *delta, CollisionWork *work);

void copyTriangle(StageTriangle *out, const StageTriangle *in);
void triangleVertices(Vec4 *a, Vec4 *b, Vec4 *c, const StageTriangle *in);
void makeCollisionFace(CollisionFace *out, const StageTriangle *in);
void getTriangleFace(CollisionFace *out, const StageTriangle *in);
float planeDistance(const Vec4 *point, const Vec4 *direction, const Vec4 *origin, const Vec4 *normal);
int insideTriangle(const Vec4 *point, const Vec4 *normal, const Vec4 *c, const Vec4 *b,
                   const Vec4 *a, float threshold);
int insideSampleTriangle();
int samplePlaneSide(CollisionWork *work);
int trianglePlaneSide(CollisionWork *work);
void traceSubtract(Vec4 *out, const Vec4 *a, const Vec4 *b);
void traceOffset(Vec4 *out, const Vec4 *a, const Vec4 *dir, float amount);
float traceDot(const Vec4 *a, const Vec4 *b);
float traceDistance(const Vec4 *a, const Vec4 *b);

void intersectTriangle(float threshold, const Vec4 *start, const Vec4 *a, const Vec4 *b,
                       const Vec4 *c, const Vec4 *normal, const Vec4 *direction);
void readIntersections(CollisionWork *work, Vec4 *line, Vec4 *normal);
void saveIntersections(CollisionWork *work);
void writeIntersections(CollisionResult *out, const CollisionWork *work);
int projectGroup(const CollisionGroup *group, const CollisionBody *body, int strict);
int nearestInGroup(const CollisionGroup *group, const CollisionBody *body, int strict);
int firstInGroup(const CollisionGroup *group, const CollisionBody *body);
int collectInGroup(const CollisionGroup *group, CollisionWork *w, int strict);

int projectLeaf(CollisionBody *body, int strict);
int nearestInLeaf(CollisionBody *body, int strict);
int firstInLeaf(CollisionBody *body);
int collectInLeaf(CollisionBody *body, int strict);

int collectStageHits(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask,
                     unsigned flags, StageHit *list, int capacity, int *count);
int collectStageHitsStrict(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask,
                           unsigned flags, StageHit *list, int capacity, int *count);
int collectStageHitsFiltered(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask,
                             unsigned flags, StageHit *list, int capacity, int *count, int strict);
