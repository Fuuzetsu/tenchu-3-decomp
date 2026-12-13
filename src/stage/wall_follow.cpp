#include "wall_cling.h"

int followWall(Actor *actor)
{
    struct {
        Vec4 normal, point, delta;
        int obstruction;
        Vec4 otherPoint;
        WallCling *wall;
        CollisionResult hit;
        int reserved;
        float otherAngle, angle;
        Vec4 otherNormal, back;
        float reach, travel;
        int type;
    } s;
    float distance;
    Vec4 increment;
    s.wall = &actor->wall;
    s.obstruction = 0;
    s.delta.x = actor->movement.x;
    s.delta.z = actor->movement.z;
    s.delta.y = s.delta.w = 0;
    normalizedVector(&increment, &s.delta);
    if (increment.x == 0 && increment.z == 0)
        return 0;
    distance = squareRoot(s.delta.x * s.delta.x + s.delta.z * s.delta.z) + actor->type->radius;
    copyVector(&actor->position, &actor->previousPosition);
    actor->position.y -= 60;
    s.type = probeWallDistance(actor, &s.hit, &s.point, &increment, distance + 40, &s.travel);
    if (s.type != NoWall) {
        if (distance + 5 > s.travel) {
            if (s.type == TerrainWall) {
                if (crossesTerrainWall(actor, &s.point, &increment, distance + 5)) {
                    actor->movement.x = 0;
                    actor->movement.z = 0;
                    return 3;
                }
            } else {
                actor->movement.x = 0;
                actor->movement.z = 0;
                return 3;
            }
        }
        s.obstruction = 1;
    }

    // Check the leading shoulder at head height before measuring the wall at the waist.
    s.delta.x = increment.x * distance * 0.86f;
    s.delta.z = increment.z * distance * 0.86f;
    actor->position.x += s.delta.x + actor->movement.x;
    actor->position.z += s.delta.z + actor->movement.z;
    actor->position.y = actor->previousPosition.y - 170;
    s.back.x = sine(actor->lighting.rotation.y);
    s.back.z = cosine(actor->lighting.rotation.y);
    s.back.y = s.back.w = 0;
    s.reach = actor->type->radius + 50;
    switch (probeWallDistance(actor, &s.hit, &s.point, &s.back, s.reach, &s.travel)) {
    case NoWall:
        actor->movement.x = 0;
        actor->movement.z = 0;
        s.wall->edgeDelay = 10;
        return 0;
    case TriangleWall:
        if (s.hit.face.flags & 0x100000) {
            actor->movement.x = 0;
            actor->movement.z = 0;
            if (s.wall->missingFrames) {
                s.wall->edgeDelay = 10;
                return 0;
            }
            return 3;
        }
    }

    actor->position.y = actor->previousPosition.y - 60;
    s.reach = actor->radius * 1.2f;
    switch (probeWallNormal(actor, &s.hit, &s.point, &s.normal, &s.back, s.reach)) {
    case NoWall:
        actor->movement.x = 0;
        actor->movement.z = 0;
        s.wall->edgeDelay = 10;
        return 0;
    case TriangleWall:
        if (s.hit.face.flags & 0x100000) {
            actor->movement.x = 0;
            actor->movement.z = 0;
            return 3;
        }
    }

    // If the trailing side is in open space, extend the current wall across it.
    actor->position.x -= s.delta.x * 2;
    actor->position.z -= s.delta.z * 2;
    switch (probeWallNormal(actor, &s.hit, &s.otherPoint, &s.otherNormal, &s.back, s.reach)) {
    case NoWall:
        scaleXYZ(&s.otherNormal, &s.back, -1);
        scaleXYZ(&s.otherPoint, &s.otherNormal, actor->radius);
        subtractVector(&s.otherPoint, &actor->position, &s.otherPoint);
    }
    s.angle = headingXZ(s.normal.x, s.normal.z);
    s.otherAngle = headingXZ(s.otherNormal.x, s.otherNormal.z);
    s.travel = wrapAngle(s.angle - s.otherAngle);
    if (absoluteValue(s.travel) > 0.83775806f) {
        actor->movement.x = 0;
        actor->movement.z = 0;
        if (s.wall->missingFrames) {
            s.wall->edgeDelay = 10;
            return 0;
        }
        return 3;
    }

    s.travel = headingXZ(s.otherPoint.x - s.point.x, s.otherPoint.z - s.point.z);
    s.angle = wrapAngle(actor->lighting.rotation.y - s.travel);
    s.travel = 0.0f > s.angle ? wrapAngle(s.travel - 1.5707964f) : wrapAngle(s.travel + 1.5707964f);
    if (absoluteValue(wrapAngle(s.travel - actor->lighting.rotation.y)) > 1.0471976f) {
        actor->movement.x = 0;
        actor->movement.z = 0;
        if (s.wall->missingFrames) {
            s.wall->edgeDelay = 10;
            return 0;
        }
        return 3;
    }
    s.wall->heading = s.travel;
    s.wall->targetHeading = s.wall->heading;
    actor->lighting.rotation.y = s.wall->heading;
    s.point.x = (s.point.x + s.otherPoint.x) / 2;
    s.point.z = (s.point.z + s.otherPoint.z) / 2;
    s.point.x -= sine(s.wall->heading) * actor->type->radius;
    s.point.z -= cosine(s.wall->heading) * actor->type->radius;
    actor->movement.x = s.point.x - actor->previousPosition.x;
    actor->movement.z = s.point.z - actor->previousPosition.z;
    if (!s.obstruction) {
        distance += 40;
        actor->position.x = increment.x * distance + actor->previousPosition.x;
        actor->position.z = increment.z * distance + actor->previousPosition.z;
        s.wall->ahead = probeWallDistance(actor, &s.hit, &s.point, &s.back,
                                          actor->type->radius * 2.5f, &s.travel);
        if (s.wall->ahead)
            s.wall->missingFrames = 0;
        else if (s.wall->missingFrames < 100)
            ++s.wall->missingFrames;
    }
    s.wall->edgeDelay = 0;
    return 0;
}
