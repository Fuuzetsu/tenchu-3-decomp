#pragma once

#include "task.h"
#include "game_math.h"

struct CollisionBody : Task {
    Vec4 position;
    Vec4 rotation;
    float radius, height;
    union { float health; unsigned healthBits; };
    float damage, maxHealth, previousHealth;
    short unknown58, impactTime;
    int unknown5c;
    Vec4 segmentStart, segmentEnd;
    float segmentRadius;
    short category;
    unsigned short collisionFlags;
    signed char bodyType, shape;
    signed char contactType, unknown8b;
    CollisionBody *contact, *source;
    unsigned damageFlags;
    unsigned short serial;
    unsigned char flags9a, flags9b, flags9c;
    unsigned char unknown9d[3];
};

struct CollisionFace {
    Vec4 a, b, c;
    Vec4 normal;
    Vec4 unknown40;
    unsigned flags;
    unsigned unknown54, unknown58, unknown5c;
};

struct CollisionResult {
    Vec4 unknown00;
    Vec4 point;
    unsigned unknown20, unknown24, unknown28;
    short count;
    short unknown2e;
    Vec4 unknown30, unknown40, unknown50, unknown60, unknown70, unknown80;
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

enum PlaneSide { BehindPlane = 1, InFrontOfPlane = 16, OnPlane = 256 };
int pointPlaneSide(const Vec4 *point, const Vec4 *origin, const Vec4 *normal);
int traceStageLine(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags);
int testBodyContacts(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags);
