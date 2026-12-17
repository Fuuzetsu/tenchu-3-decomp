#include "actor_terrain.h"
#include "item_use.h"
#include "ledge.h"
#include "screen.h"
#include "stealth.h"
#include "terrain.h"

#define FOLLOW_LIMIT (gameFlags & Timing50Hz ? 12.96f : 10.8f)
#define SLOPE_PUSH (gameFlags & Timing50Hz ? 9.6f : 8.0f)

#define CHECK_GROUND_FLAGS(actor)                              \
    if (actor->groundContact.face.flags & 0x80)                \
        actor->combatFlags |= 0x100000;                        \
    if (actor->groundContact.face.flags & 32)                  \
        actor->combatFlags |= 0x1000;                          \
    if (actor->groundContact.face.flags & 0x400000)            \
        actor->flags |= 0x20000000;                            \
    else                                                       \
        actor->flags &= ~0x20000000

void followGround(Actor *actor)
{
    struct {
        int supported;
        float ground;
        Vec4 delta;
        float faceRise;
        int contacts;
        float terrainRise, speedSquared, rise;
        unsigned char unused[3];
        signed char material;
    } s;
    unsigned mask;
    s.supported = 0;
    mask = 0x20000;
    (void)mask;  // The actual trace below uses 0x20080.
    s.faceRise = 0;
    s.terrainRise = 0;
    s.rise = 0;
    if (actor->stateFlags & StateOnWall) {
        jointPosition(&actor->position, &actor->lighting, 1);
        addPosition(&actor->position, &actor->stagePosition);
        scaleXYZInPlace(&actor->position, 0.5f);
        actor->position.y = actorBaseHeight(actor) - 90;
    } else {
        actor->position.x = actor->stagePosition.x;
        actor->position.y = actorBaseHeight(actor) - 90;
        actor->position.z = actor->stagePosition.z;
        if (actor->flags & 64)
            applyForwardOffset(actor, &actor->position);
    }
    s.delta.x = s.delta.z = 0;
    s.delta.w = 0;
    s.delta.y = 150;
    s.contacts = testBodyContacts(actor, &s.delta, &actor->groundContact, 0x20080, 0);
    if (s.contacts & 1) {
        CHECK_GROUND_FLAGS(actor);
        if (actor->groundContact.face.flags & 0x20000) {
            s.faceRise = actorBaseHeight(actor) - actor->groundContact.point.y;
            s.rise = s.faceRise;
            actor->landingPosition.x = actor->groundContact.point.x;
            actor->landingPosition.y = actor->groundContact.point.y;
            actor->landingPosition.z = actor->groundContact.point.z;
            setActorSurface(actor, actor->groundContact.face.flags);
            s.supported = 1;
        }
    }
    actor->position.y += s.delta.y;
    s.ground = terrainContactHeight(&actor->position, &s.delta, &s.contacts, (unsigned char *)&s.material);
    if (actor->position.y >= s.ground) {
        actor->flags &= ~0x20000000;
        s.terrainRise = actorBaseHeight(actor) - s.ground;
        actor->landingPosition.x = actor->position.x;
        actor->landingPosition.y = s.ground;
        actor->landingPosition.z = actor->position.z;
        if (s.supported) {
            s.supported = 1;
            if (s.terrainRise > s.faceRise) {
                actor->surface = s.material & 7;
                resetSurfaceView(actor);
                s.rise = s.terrainRise;
            } else {
                s.rise = s.faceRise;
            }
        } else {
            s.supported = 1;
            if (s.contacts) {
                actor->carryX += s.delta.x * SLOPE_PUSH;
                actor->carryZ += s.delta.z * SLOPE_PUSH;
                actor->flags |= 0x10000000;
                s.supported = !(actor->stateFlags & StateOnWall);
            }
            actor->surface = s.material & 7;
            resetSurfaceView(actor);
            s.rise = s.terrainRise;
        }
    }
    s.speedSquared = actor->movement.x * actor->movement.x + actor->movement.z * actor->movement.z;
    if (s.speedSquared < 100) {
        if (s.rise < -FOLLOW_LIMIT)
            s.rise = -FOLLOW_LIMIT;
        else if (s.rise > FOLLOW_LIMIT)
            s.rise = FOLLOW_LIMIT;
    }
    actor->lighting.position.y -= s.rise;
    if (s.supported)
        return;
    if ((actor->flags & 0x400) || actor->health < 1.0f) {
        actor->stateFlags |= 0x200;
        unpairActors(actor);
        return;
    }
    actor->stateFlags &= ~StateLowStance;
    setActorAction(actor, 28);
}

void correctClimbHeight(Actor *actor)
{
    struct {
        int supported;
        float ground;
        Vec4 delta;
        int contacts;
        float reach, correction;
        unsigned char unused[3];
        signed char material;
    } s;
    s.supported = 0;
    s.correction = 0;
    jointPosition(&actor->position, &actor->lighting, 1);
    jointPosition(&s.delta, &actor->lighting, 25);
    actor->position.x = s.delta.x;
    actor->position.z = s.delta.z;
    s.reach = s.delta.y - actor->position.y;
    s.delta.x = s.delta.z = s.delta.w = 0;
    s.delta.y = s.reach + 10;
    s.contacts = testBodyContacts(actor, &s.delta, &actor->groundContact, 0x20080, 0);
    if (s.contacts & 1) {
        CHECK_GROUND_FLAGS(actor);
        if (actor->groundContact.face.flags & 0x20000) {
            if (s.reach > actor->groundContact.distance)
                s.correction = actor->groundContact.distance - s.reach;
            setActorSurface(actor, actor->groundContact.face.flags);
            s.supported = 1;
        }
    }
    actor->position.y += s.reach;
    s.ground = terrainContactHeight(&actor->position, &s.delta, &s.contacts, (unsigned char *)&s.material);
    if (actor->position.y >= s.ground) {
        actor->flags &= ~0x20000000;
        s.ground -= actor->position.y;
        if (s.correction > s.ground || !s.supported) {
            actor->surface = s.material & 7;
            resetSurfaceView(actor);
            s.correction = s.ground;
            s.supported = 1;
        }
    }
    if (s.correction < -2)
        s.correction = -2;
    actor->lighting.position.y += s.correction;
}

int checkActorLanding(Actor *actor)
{
    struct {
        int landed;
        Vec4 delta, spare;
        float correction;
        int contacts;
        int unused;
        float margin, terrainDelta;
        CollisionResult hit;
        float descent;
        unsigned char padding[3];
        signed char material;
    } s;
    float ground;
    s.correction = 0;
    s.landed = 0;
    s.unused = 0;
    s.descent = 0;
    copyVector(&actor->position, &actor->stagePosition);
    s.margin = 60;
    if (actor->stagePosition.y > actor->previousPosition.y) {
        actor->position.y = actor->previousPosition.y;
        s.descent = actor->stagePosition.y - actor->previousPosition.y;
    }
    actor->position.y -= s.margin;
    s.delta.y = actor->movement.y + s.margin + s.descent;
    s.delta.x = s.delta.z = 0;
    s.delta.w = s.spare.w = 0;
    s.contacts = testBodyContacts(actor, &s.delta, &s.hit, 0x20000, 0);
    if (s.contacts & 1) {
        // This flag comes from the actor's stored contact even though
        // the landing point and surface come from the new trace.
        if (actor->groundContact.face.flags & 0x400000)
            actor->flags |= 0x20000000;
        else
            actor->flags &= ~0x20000000;
        actor->flags |= ActorLanded;
        setActorSurface(actor, s.hit.face.flags);
        actor->landingPosition.x = s.hit.point.x;
        actor->landingPosition.y = s.hit.point.y;
        actor->landingPosition.z = s.hit.point.z;
        actor->landingPosition.w = 1;
        s.correction = s.hit.point.y - actor->stagePosition.y;
        s.landed = 1;
    }
    actor->position.x = actor->stagePosition.x;
    actor->position.y += s.delta.y + s.correction;
    actor->position.z = actor->stagePosition.z;
    ground = terrainContactHeight(&actor->position, &s.delta, &s.contacts, (unsigned char *)&s.material);
    if (actor->position.y >= ground) {
        s.terrainDelta = ground - actor->stagePosition.y;
        if (!s.landed || (s.landed && s.terrainDelta > s.correction)) {
            if (s.contacts) {
                actor->carryX += s.delta.x * SLOPE_PUSH;
                actor->carryZ += s.delta.z * SLOPE_PUSH;
                actor->flags |= 0x10000000;
            }
            if (!s.contacts || distanceXZ(&actor->previousPosition, &actor->stagePosition) == 0.0f) {
                actor->flags |= ActorLanded;
                actor->flags &= ~0x20000000;
                actor->surface = s.material & 7;
                resetSurfaceView(actor);
                s.correction = s.terrainDelta;
                actor->landingPosition.x = actor->position.x;
                actor->landingPosition.z = actor->position.z;
                actor->landingPosition.y = ground;
                actor->landingPosition.w = 1;
            }
        }
        s.landed = 1;
    }
    if (s.landed) {
        actor->lighting.position.y += s.correction;
        actor->stagePosition.y += s.correction;
        actor->movement.y = 0;
        return 1;
    }
    return 0;
}
