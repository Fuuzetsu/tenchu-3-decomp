#include "ledge.h"
#include "stage_collision.h"

#define STOP_SLIDE()           \
    actor->movement.x = 0;     \
    actor->movement.z = 0

int moveAlongLedge(Actor *actor, const Vec4 *start)
{
    struct {
        float rise, scale, depth;
        StageHit *contact;
        Vec4 side;
        float minZ, overlap;
        Vec4 firstNormal;
        float forwardReach;
        int corrections, right;
        Vec4 delta, normal, firstPoint;
        float push;
        int count;
        float maxX, distance, minX;
        CollisionResult result;
        int reserved;
        float difference;
        StageHit hits[16];
        float separation, angle;
        int i;
        float maxZ, heading;
        Vec4 forward, secondNormal;
        float tangent;
    } s;
    s.corrections = 0;
    s.right = 0;
    if (actor->movement.x == 0 && actor->movement.z == 0)
        return 0;
    actor->ledge.terrain = 1;
    s.minX = s.minZ = s.maxX = s.maxZ = 0;
    zeroVector(&actor->contactNormal);
    if (actor->animation == 58) {
        s.angle = wrapAngle(actor->lighting.rotation.y - 1.5707964f);
        s.side.x = sine(s.angle);
        s.side.z = cosine(s.angle);
        s.right = 0;
    } else {
        s.angle = wrapAngle(actor->lighting.rotation.y + 1.5707964f);
        s.side.x = sine(s.angle);
        s.side.z = cosine(s.angle);
        s.right = 1;
    }
    s.side.y = s.side.w = 0;
    s.distance = squareRoot(actor->movement.x * actor->movement.x +
                            actor->movement.z * actor->movement.z) + actor->radius;
    scaleXYZ(&s.delta, &s.side, -s.distance);
    copyVector(&actor->position, start);
    actor->position.y = actor->lighting.position.y + 140 - ledgeHeightOffset(actor);
    s.delta.y = -(170.0f - ledgeHeightOffset(actor));

    // Check for a wall across the path and collect nearby face normals.
    if (collectStageHits(actor, &s.delta, &s.result, 0x840000, 0, s.hits, 16, &s.count)) {
        if (s.result.count) {
            faceNormal(&s.normal, &s.result.face);
            if (0.6f > s.normal.y) {
                STOP_SLIDE();
                return 0;
            }
            s.heading = headingXZ(s.normal.x, s.normal.z);
            s.difference = wrapAngle(actor->lighting.rotation.y - s.heading);
            if (absoluteValue(s.difference) > 0.7853982f) {
                STOP_SLIDE();
                return 0;
            }
        }
        s.distance *= s.distance;
        for (s.i = 0; s.i < s.count; ++s.i) {
            s.contact = &s.hits[s.i];
            getTriangleFace(&s.result.normalFace, s.contact->triangle);
            s.separation = horizontalDistanceSquared(&s.contact->point, &actor->position);
            if (s.distance > s.separation) {
                faceNormal(&s.normal, &s.result.normalFace);
                if (0.6f > s.normal.y) {
                    s.heading = headingXZ(s.normal.x, s.normal.z);
                    s.difference = headingXZ(actor->movement.x, actor->movement.z);
                    s.difference = wrapAngle(s.difference - s.heading - 3.1415927f);
                    if (0.7853982f > absoluteValue(s.difference)) {
                        STOP_SLIDE();
                        return 0;
                    }
                }
                // This test also runs for upward normals, reusing the prior angle.
                if (absoluteValue(s.difference + 3.1415927f) > 0.7853982f) {
                    s.overlap = actor->radius - squareRoot(s.separation);
                    s.push = s.normal.x * s.overlap;
                    if (s.minX > s.push)
                        s.minX = FLOAT_COMPONENT(s.push);
                    else if (s.push > s.maxX)
                        s.maxX = FLOAT_COMPONENT(s.push);
                    s.push = s.normal.z * s.overlap;
                    if (s.minZ > s.push)
                        s.minZ = FLOAT_COMPONENT(s.push);
                    else if (s.push > s.maxZ)
                        s.maxZ = FLOAT_COMPONENT(s.push);
                    addPosition(&actor->contactNormal, &s.normal);
                    ++s.corrections;
                }
            }
        }
    }
    if (s.corrections) {
        actor->movement.x += s.minX + s.maxX;
        actor->movement.z += s.minZ + s.maxZ;
    }

    s.forward.x = -sine(actor->lighting.rotation.y);
    s.forward.z = -cosine(actor->lighting.rotation.y);
    s.forward.y = s.forward.w = 0;
    s.rise = 40;
    s.depth = 80;
    s.scale = 1;
    switch (currentStage) {
    case 5:
        s.rise = 45;
        s.depth = 85;
    }
    addVector(&actor->position, &actor->lighting.position, &actor->movement);
    actor->position.y -= ledgeHeightOffset(actor);
    s.forwardReach = !actor->ledge.smallFace ? 25.0f : 12.5f;
    actor->position.x += s.forward.x * s.forwardReach * s.scale;
    actor->position.z += s.forward.z * s.forwardReach * s.scale;
    actor->position.y -= s.rise;
    s.delta.x = s.forward.x * 7;
    s.delta.z = s.forward.z * 7;
    s.delta.y = FLOAT_COMPONENT(s.depth);
    s.delta.w = 0;
    if (traceActorSurface(actor, &s.delta, &s.result, 0x20000, 0)) {
        if (s.result.face.flags & 0x10000) {
            STOP_SLIDE();
            actor->contactNormal.x = FLOAT_COMPONENT(s.side.x);
            actor->contactNormal.z = FLOAT_COMPONENT(s.side.z);
            return 3;
        }
        actor->ledge.terrain = 0;
        actor->lighting.position.y = actor->ledge.axisAligned ? actor->lighting.position.y :
                                     s.result.point.y + ledgeHeightOffset(actor);

        // Two lateral probes determine the heading for the new edge.
        if ((s.result.face.flags & 2) || actor->ledge.corner == 1) {
            s.distance = actor->radius + 80;
            s.delta.x = s.forward.x * s.distance;
            s.delta.z = s.forward.z * s.distance;
            s.delta.y = s.delta.w = 0;
            actor->position.x = s.side.x * actor->radius * 0.8f + actor->lighting.position.x - s.forward.x * 40;
            actor->position.z = s.side.z * actor->radius * 0.8f + actor->lighting.position.z - s.forward.z * 40;
            actor->position.y = actor->lighting.position.y + 30 - ledgeHeightOffset(actor);
            if (traceBodyStrict(actor, &s.delta, &s.result, 0x840000, 0)) {
                faceNormal(&s.firstNormal, &s.result.face);
                s.firstPoint.x = FLOAT_COMPONENT(s.result.point.x);
                s.firstPoint.y = FLOAT_COMPONENT(s.result.point.y);
                s.firstPoint.z = FLOAT_COMPONENT(s.result.point.z);
                s.firstPoint.w = 0;
                actor->position.x += -s.side.x * 2 * actor->radius * 0.8f;
                actor->position.z += -s.side.z * 2 * actor->radius * 0.8f;
                if (traceBodyStrict(actor, &s.delta, &s.result, 0x840000, 0)) {
                    faceNormal(&s.secondNormal, &s.result.face);
                    s.tangent = headingXZ(s.result.point.x - s.firstPoint.x, s.result.point.z - s.firstPoint.z);
                    if (!s.right)
                        s.tangent = wrapAngle(s.tangent - 1.5707964f);
                    else
                        s.tangent = wrapAngle(s.tangent + 1.5707964f);
                    actor->ledge.targetHeading = FLOAT_COMPONENT(s.tangent);
                }
            }
        }
        actor->ledge.atEnd = 0;
    } else {
        actor->ledge.atEnd = 1;
    }
    actor->ledge.corner = 0;
    return 0;
}
