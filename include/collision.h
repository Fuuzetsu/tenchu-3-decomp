#pragma once

#include "task.h"
#include "game_math.h"

struct CollisionBody : Task {
    Vec4 position;
    Vec4 rotation;
    float radius, height;
    float health, unknown4c, maxHealth, previousHealth;
    unsigned char unknown58[8];
    Vec4 segmentStart, segmentEnd;
    float segmentRadius;
    short category;
    unsigned short collisionFlags;
    signed char bodyType, shape;
    signed char contactType, unknown8b;
    CollisionBody *contact, *source;
    unsigned unknown94;
    unsigned short serial;
    unsigned char flags9a, flags9b, flags9c;
    unsigned char unknown9d[3];
};

struct CollisionFace {
    Vec4 vertices[3];
    Vec4 normal;
    unsigned char unknown40[0x10];
    unsigned flags;
    unsigned char unknown54[0xc];
};

struct CollisionResult {
    unsigned char unknown00[0x10];
    Vec4 point;
    unsigned char unknown20[0xc];
    short count;
    unsigned char unknown2e[0x62];
    CollisionFace face;
};

void setBodySegment(CollisionBody *body, const Vec4 *start, const Vec4 *end);
void setBodyHeading(CollisionBody *body, const Vec4 *position, float heading);
void setBodyTransform(CollisionBody *body, const Vec4 *position, const Vec4 *rotation);
void initBody(CollisionBody *body, const Vec4 *position, const Vec4 *rotation,
              float radius, float height, short category);
void copyCollision(CollisionResult *out, const CollisionResult *in);
void faceNormal(Vec4 *out, const CollisionFace *face);
int traceBody(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags);
int traceBodyFiltered(CollisionBody *body, const Vec4 *delta, CollisionResult *hit,
                      unsigned mask, unsigned flags, int filter);
int checkBodyRadius(CollisionBody *body, float radius, int option, CollisionResult *hit,
                    unsigned mask, unsigned flags);
int clipStageLine(const Vec4 *start, const Vec4 *end, Vec4 *out, Vec4 *normal, int option);
int clipStageRadius(const Vec4 *position, float radius, const Vec4 *offset, Vec4 *out, int option);
int querySurface(const Vec4 *position, float margin, float *height, unsigned char *material);
