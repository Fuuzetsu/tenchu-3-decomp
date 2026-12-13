#include "wall_cling.h"
#include "stage_maps.h"

int beginWallCling(Actor *actor, int checkAngle, float heading)
{
    struct {
        Vec4 axis[4];
        int reserved;
        float difference, dx, dz, angleToHit;
        Vec4 normal, delta, point, terrainPoint;
        float reach;
        int found;
        Vec4 otherPoint;
        WallCling *wall;
        CollisionResult hit;
        int spare;
        Vec4 high;
        float otherAngle;
        int i;
        float angle;
        Vec4 otherNormal, back;
        int moving;
        float heading;
    } s;
    s.wall = &actor->wall;
    s.found = 0;
    s.moving = 0;
    if (!isPlayerActor(actor))
        return 0;
    if (stageActors.alertLevel == 8)
        return 0;
    if (checkStageAlignment(actor) == 2)
        return 0;
    if (actor->stickSpeed > 1) {
        s.moving = 1;
        heading = actor->stickHeading;
    } else {
        heading = wrapAngle(actor->lighting.rotation.y);
    }
    s.reach = actor->radius * (s.moving ? 1.6f : 1.2f);
    s.delta.x = sine(heading) * s.reach;
    s.delta.z = cosine(heading) * s.reach;
    s.delta.y = s.delta.w = 0;
    copyVector(&actor->position, &actor->stagePosition);
    actor->position.y -= 170;
    if (traceStageLine(actor, &s.delta, &s.hit, 0x840000, 0)) {
        if (s.hit.count) {
            if (s.hit.face.flags & 0x100000)
                return 0;
            faceNormal(&s.normal, &s.hit.face);
        } else if (s.hit.normalCount) {
            if (s.hit.normalFace.flags & 0x100000)
                return 0;
            if (s.moving) {
                s.dx = s.hit.normalPoint.x - actor->position.x;
                s.dz = s.hit.normalPoint.z - actor->position.z;
                if (s.dx == 0 && s.dz == 0)
                    return 0;
                s.angleToHit = headingXZ(s.dx, s.dz);
                if (absoluteValue(wrapAngle(s.angleToHit - heading - 3.1415927f)) > 0.7853982f)
                    return 0;
            }
            faceNormal(&s.normal, &s.hit.normalFace);
        }
        if (absoluteValue(s.normal.y) > 0.3f)
            return 0;
        if (checkAngle) {
            s.angle = headingXZ(-s.normal.x, -s.normal.z);
            s.difference = wrapAngle(heading - s.angle);
            if (1.3962635f > absoluteValue(s.difference))
                return 0;
        }
        s.normal.y = 0;
        normalizeXYZ(&s.normal);
        s.found = 1;
    }

    // Try the four terrain axes when there is no stage triangle at head height.
    if (!s.found) {
        s.axis[0].x = 1;
        s.axis[0].y = 0;
        s.axis[0].z = 0;
        s.axis[0].w = 0;
        s.axis[1].x = 0;
        s.axis[1].y = 0;
        s.axis[1].z = -1;
        s.axis[1].w = 0;
        s.axis[2].x = -1;
        s.axis[2].y = 0;
        s.axis[2].z = 0;
        s.axis[2].w = 0;
        s.axis[3].x = 0;
        s.axis[3].y = 0;
        s.axis[3].z = 1;
        s.axis[3].w = 0;
        for (s.i = 0; s.i < 4; ++s.i) {
            if (checkAngle) {
                if (s.delta.x > 0 && s.axis[s.i].x > 0)
                    continue;
                if (0.0f > s.delta.x && 0.0f > s.axis[s.i].x)
                    continue;
                if (s.delta.z > 0 && s.axis[s.i].z > 0)
                    continue;
                if (0.0f > s.delta.z && 0.0f > s.axis[s.i].z)
                    continue;
            }
            if (findTerrainWall(actor, &s.axis[s.i], &s.point, &s.normal, s.reach + heightMapSpacing)) {
                s.found = 1;
                break;
            }
        }
    }
    if (!s.found)
        return 0;

    // Both shoulder samples must have support up to head height.
    s.angle = headingXZ(s.normal.x, s.normal.z);
    s.angle = wrapAngle(s.angle + 1.5707964f);
    s.delta.x = sine(s.angle) * 0.86f * actor->type->radius;
    s.delta.z = cosine(s.angle) * 0.86f * actor->type->radius;
    actor->position.x += s.delta.x;
    actor->position.z += s.delta.z;
    actor->position.y = actor->stagePosition.y - 60;
    scaleXYZ(&s.back, &s.normal, -1);
    s.back.y = 0;
    normalizeXYZ(&s.back);
    switch (probeWallNormal(actor, &s.hit, &s.point, &s.normal, &s.back, s.reach)) {
    default:
        return 0;
    case TerrainWall:
        copyVector(&s.high, &actor->position);
        s.high.y = actor->stagePosition.y - 170;
        if (!reachesTerrain(&s.high, &s.back, s.reach * 2, &s.terrainPoint))
            return 0;
        break;
    case TriangleWall:
        if (s.hit.face.flags & 0x100000)
            return 0;
    }
    actor->position.x -= s.delta.x * 2;
    actor->position.z -= s.delta.z * 2;
    switch (probeWallNormal(actor, &s.hit, &s.otherPoint, &s.otherNormal, &s.back, s.reach)) {
    default:
        return 0;
    case TerrainWall:
        copyVector(&s.high, &actor->position);
        s.high.y = actor->stagePosition.y - 170;
        if (!reachesTerrain(&s.high, &s.back, s.reach * 2, &s.terrainPoint))
            return 0;
        break;
    case TriangleWall:
        if (s.hit.face.flags & 0x100000)
            return 0;
    }

    s.angle = headingXZ(s.normal.x, s.normal.z);
    s.otherAngle = headingXZ(s.otherNormal.x, s.otherNormal.z);
    s.heading = wrapAngle(s.angle - s.otherAngle);
    if (absoluteValue(s.heading) > 0.83775806f)
        return 0;
    actor->lighting.position.x = (s.point.x + s.otherPoint.x) / 2;
    actor->lighting.position.z = (s.point.z + s.otherPoint.z) / 2;
    s.heading = headingXZ(s.otherPoint.x - s.point.x, s.otherPoint.z - s.point.z);
    s.otherAngle = headingXZ(actor->lighting.position.x - actor->stagePosition.x,
                             actor->lighting.position.z - actor->stagePosition.z);
    s.angle = wrapAngle(s.otherAngle - s.heading);
    s.heading = 0.0f > s.angle ? wrapAngle(s.heading - 1.5707964f) : wrapAngle(s.heading + 1.5707964f);
    actor->lighting.position.x -= sine(s.heading) * actor->type->radius;
    actor->lighting.position.z -= cosine(s.heading) * actor->type->radius;
    s.wall->heading = s.heading;
    s.wall->targetHeading = s.heading;
    s.wall->unknown1d = 0;
    actor->stagePosition.x = actor->lighting.position.x;
    actor->stagePosition.z = actor->lighting.position.z;
    actor->previousPosition.x = actor->lighting.position.x;
    actor->previousPosition.z = actor->lighting.position.z;
    setActorAction(actor, 63);
    return 1;
}
