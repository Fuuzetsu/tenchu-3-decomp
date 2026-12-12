#include "collision.h"

void setBodySegment(CollisionBody *body, const Vec4 *start, const Vec4 *end)
{
    copyVector(&body->segmentStart, start);
    copyVector(&body->segmentEnd, end);
}

void setBodyHeading(CollisionBody *body, const Vec4 *position, float heading)
{
    copyVector(&body->position, position);
    body->rotation.y = heading;
}

void setBodyTransform(CollisionBody *body, const Vec4 *position, const Vec4 *rotation)
{
    copyVector(&body->position, position);
    copyVector(&body->rotation, rotation);
}

void initBody(CollisionBody *body, const Vec4 *position, const Vec4 *rotation,
              float radius, float height, short category)
{
    setBodyTransform(body, position, rotation);
    body->radius = radius;
    body->height = height;
    body->category = category;
    body->collisionFlags = 0;
    body->bodyType = 2;
    body->shape = 0;
    body->source = 0;
    body->contact = 0;
    body->flags9a = 0;
    body->flags9b = 0;
    body->flags9c = 0;
    body->group = 16;
}

void copyCollision(CollisionResult *out, const CollisionResult *in)
{
    *out = *in;
}

void faceNormal(Vec4 *out, const CollisionFace *face)
{
    out->x = face->normal.x;
    out->y = face->normal.y;
    out->z = face->normal.z;
    *(unsigned *)&out->w = 0;
}

int traceBody(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags)
{
    return traceBodyFiltered(body, delta, hit, mask, flags, 0);
}

int checkBodyContacts(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags);

int testBodyContacts(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags)
{
    int result = 0;
    if (checkBodyContacts(body, delta, hit, mask, flags)) {
        if (hit->count)
            result |= 1;
        if (hit->normalCount)
            result |= 2;
        return result;
    }
    return result;
}
