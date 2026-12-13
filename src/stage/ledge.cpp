#include "ledge.h"
#include "enemy.h"
#include "stage_collision.h"

void setActorSurface(Actor *actor, unsigned flags)
{
    actor->surface = (flags >> 8) & 7;
}

float ledgeHeightOffset(Actor *actor)
{
    float offset = 0;
    switch (actor->type->character) {
    case 95: case 103:
        offset = -60;
    }
    return offset;
}

void turnAlongLedge(Actor *actor)
{
    LedgeGrab *edge = &actor->ledge;
    float increment, delta;
    if (actor->lighting.rotation.y != edge->targetHeading) {
        delta = wrapAngle(edge->targetHeading - actor->lighting.rotation.y);
        if (0.0f > delta)
            increment = delta > -0.05235988f ? delta : -0.05235988f;
        else
            increment = 0.05235988f > delta ? delta : 0.05235988f;
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, increment);
        edge->heading = actor->lighting.rotation.y;
    }
}

int tryGrabLedge(Actor *actor, Vec4 *offset)
{
    struct {
        int usable, blocked, count;
        CollisionFace *face;
        CollisionResult result;
        int reserved, useNormal;
        StageHit hits[16];
        int i, found;
    } s;
    StageHit *candidate;
    s.found = 0;
    s.useNormal = 0;
    s.blocked = 0;
    s.usable = 0;
    if (collectStageHitsStrict(actor, offset, &s.result, 0x860000, 0, s.hits, 16, &s.count)) {
        if (s.result.count) {
            s.face = &s.result.face;
            if (s.face->flags & 0x850000)
                s.blocked = 1;
            else
                s.usable = 1;
        }
        if (!s.usable) {
            for (s.i = 0; s.i < s.count; ++s.i) {
                candidate = &s.hits[s.i];
                getTriangleFace(&s.result.normalFace, candidate->triangle);
                s.face = &s.result.normalFace;
                s.useNormal = 1;
                if (!(s.face->flags & 0x850000)) {
                    copyVector(&s.result.normalPoint, &candidate->point);
                    break;
                }
            }
            if (s.i >= s.count) {
                if (s.blocked)
                    return 0;
                goto terrain;
            }
        }
        setActorSurface(actor, s.face->flags);
        if (s.face->flags & 2) {
            if (checkLedgeWall(actor, &s.result, s.useNormal)) {
                actor->ledge.terrain = 0;
                actor->ledge.smallFace = 0;
                actor->ledge.wall = 1;
                s.found = 1;
            }
        } else {
            if (checkLedgeTriangle(actor, &s.result, s.useNormal)) {
                actor->ledge.terrain = 0;
                actor->ledge.wall = 0;
                s.found = 1;
            }
        }
    }
terrain:
    if (!s.found) {
        switch (currentStage) {
        case 2:
            break;
        default:
            if (findTerrainLedge(actor, offset)) {
                actor->ledge.terrain = 1;
                actor->ledge.smallFace = 0;
                actor->ledge.wall = 0;
                s.found = 1;
            }
        }
    }
    if (s.found) {
        setActorAction(actor, 26);
        actor->flags &= ~0x40000;
        actor->stateFlags |= 4;
        actor->preAction = actor->postAction = idleActor;
        // This clears even the wall flag written by the successful wall path.
        actor->ledge.wall = 0;
        actor->ledge.corner = 0;
        actor->ledge.atEnd = 0;
        actor->ledge.blockedSides = 0;
        actor->ledge.targetHeading = actor->ledge.heading;
        actor->ledge.position.y += ledgeHeightOffset(actor);
        return 1;
    }
    return 0;
}
