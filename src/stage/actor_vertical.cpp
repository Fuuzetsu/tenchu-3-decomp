#include "actor_terrain.h"
#include "character.h"
#include "enemy.h"
#include "item_use.h"
#include "ledge.h"
#include "model_draw.h"
#include "terrain.h"

int aboveTerrain(CollisionBody *body, float *height)
{
    *height = terrainHeight(&body->position);
    if (body->position.y >= *height)
        return 0;
    return 1;
}

void followHoverGround(Actor *actor)
{
    struct {
        unsigned mask;
        Vec4 delta;
        int hit;
        CollisionResult ground;
    } s;
    float height;
    s.mask = 0x20000;
    zeroVector(&s.delta);
    actor->position.x = actor->stagePosition.x;
    actor->position.z = actor->stagePosition.z;
    s.delta.y = actor->hoverOffset + 150;
    s.hit = testBodyContacts(actor, &s.delta, &s.ground, s.mask, 0);
    if (s.hit && (s.ground.face.flags & 0x20000)) {
        actor->hoverGround = s.ground.point.y;
        if (actor->position.y + 10 >= actor->hoverGround)
            actor->lighting.position.y -= actor->stagePosition.y - actor->hoverGround + 10;
    } else {
        if (actor->movement.y >= 0) {
            actor->position.y = actor->previousPosition.y - absoluteValue(actor->height);
            s.delta.y = absoluteValue(actor->height) + actor->movement.y + 10;
        } else {
            actor->position.y = actor->previousPosition.y;
            s.delta.y = -absoluteValue(actor->height) + actor->movement.y - 10;
        }
        actor->position.y += s.delta.y;
        if (!aboveTerrain(actor, &height))
            actor->lighting.position.y -= actor->stagePosition.y - height + 10;
        actor->hoverGround = height;
    }
}

int tryCeilingCling(Actor *actor)
{
    CollisionResult hit;
    Vec4 delta;
    if (actor->action != 62)
        return 0;
    if (!(activeSkills[actor->playerIndex] & ClingToCeiling))
        return 0;
    if (!(actor->buttons & LeftTrigger))
        return 0;
    if (stageActors.alertLevel == 8)
        return 0;
    delta.x = delta.z = delta.w = 0;
    delta.y = -60;
    copyVector(&actor->position, &actor->stagePosition);
    actor->position.y = actor->ceilingHeight + 30;
    if (!traceActorSurface(actor, &delta, &hit, 0x840000, 0))
        return 0;
    if (hit.face.flags & 0x100000)
        return 0;
    if (!(hit.face.flags & 0x80000))
        return 0;
    setActorAction(actor, 22);
    actor->landingPosition.y = hit.point.y;
    actor->preAction = actor->postAction = idleActor;
    return 1;
}

int handleCeilingHit(Actor *actor)
{
    struct {
        float ground;
        Vec4 normal;
        float correction;
        int steep;
        unsigned char unused[3], material;
    } s;
    s.steep = 0;
    if (actor->stateFlags & 4)
        return 0;
    if (!(actor->flags & 0x100000))
        return 0;
    if (!(actor->changeFlags & 1))
        return 0;
    actor->flags |= 0x80;
    if (tryCeilingCling(actor))
        return 1;
    if (actor->action == 62) {
        actor->flags &= ~0x80;
        if (reachFromGrapple(actor, actor->stagePosition.y))
            return 2;
        actor->flags |= 0x80;
    }
    setActorAction(actor, 28);
    actor->preAction = actor->postAction = idleActor;
    actor->flags &= ~0x100000;
    actor->combatFlags |= 8;
    actor->lighting.rotation.x = 0;
    playActorAnimation(actor, 63, 8);
    updateModelBounds(&actor->lighting);
    s.correction = actor->lighting.worldMin.y - actor->ceilingHeight;
    actor->stagePosition.y += s.correction;
    actor->lighting.position.y += s.correction;
    actor->previousPosition.y += s.correction;
    if (actor->stateFlags & 32)
        actor->cameraMode = 12;
    copyVector(&actor->position, &actor->stagePosition);
    s.ground = terrainContactHeight(&actor->position, &s.normal, &s.steep, &s.material);
    if (actor->position.y >= s.ground) {
        s.ground -= actor->stagePosition.y;
        actor->lighting.position.y += s.ground;
        actor->stagePosition.y += s.ground;
    }
    return 1;
}

void checkVerticalMotion(Actor *actor)
{
    if (actor->stateFlags & StateOnCeiling)
        return;
    if (!(actor->stateFlags & 0x200)) {
        if (actor->type->category == 3400)
            followHoverGround(actor);
        else
            followGround(actor);
        return;
    }
    if (actor->stateFlags & 4) {
        if (actor->animation == 60)
            correctClimbHeight(actor);
        else if (actor->flags & 0x80000)
            maintainLedgeGrip(actor);
        return;
    }
    if (actor->flags & 0x40000) {
        if (checkActorLanding(actor))
            return;
    } else {
        if (handleCeilingHit(actor))
            return;
    }
    checkAirborneGrab(actor);
}
