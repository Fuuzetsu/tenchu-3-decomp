#include "actor_fall.h"
#include "body_list.h"
#include "character.h"
#include "enemy.h"
#include "item_use.h"
#include "save.h"
#include "screen.h"
#include "stealth.h"

Actor *tryAirStealthAttack(Actor *actor)
{
    int bodyCount;
    Actor **actors;
    Actor *match = 0;
    if (gameFlags & SplitScreen) {
        switch (actor->type->character) {
        default:
            return 0;
        case Rikimaru: case Ayame: case Tesshu:
            break;
        }
    }
    if (currentStage != 22 && !gameSave.data.settings[0])
        return match;
    if (actor->attachment->id != 17 && actor->attachment->id != 21) {
        bodyCount = actorBodyCount;
        actors = (Actor **)actorBodies;
        match = tryStealthAttack(actor, actors, bodyCount);
    }
    return match;
}

int tryWallKick(Actor *actor)
{
    if (prepareWallKick(actor)) {
        setActorAction(actor, 20);
        actor->preAction = actor->postAction = idleActor;
        actor->flags &= ~0x100000;
        return 1;
    }
    return 0;
}

int isVersusStage()
{
    switch (currentStage) {
    case 10: case 11: case 12: case 13: case 14: case 15:
        return 1;
    }
    return 0;
}

int wallTargetInRange(Actor *actor, Actor *target, float *distance, float limit)
{
    if (!target)
        return 0;
    if (!((target->category >= 1000 && target->category < 10000) ||
          (target->category >= 1 && target->category < 10)))
        return 0;
    if (target->type->character == 10)
        return 0;
    if (target->health < 1.0f)
        return 0;
    if (target->combatFlags & 0x4000)
        return 0;
    *distance = target->position.y - actor->position.y;
    if (absoluteValue(*distance) > 300)
        return 0;
    *distance = horizontalDistanceSquared(&target->position, &actor->position);
    if (*distance > limit)
        return 0;
    return 1;
}

Actor *checkWallTarget(Actor *actor, Actor *target, float heading)
{
    Actor *found = 0;
    float angle, dist;
    if (wallTargetInRange(actor, target, &dist, 360000)) {
        angle = headingFromOffset(target->position.x - actor->position.x, target->position.z - actor->position.z);
        angle = absoluteValue(wrapAngle(angle - heading));
        if (angle > 1.9198623f)
            found = target;
    }
    return found;
}

Actor *findWallTarget(Actor *actor, float heading)
{
    Actor *found = 0;
    int i;
    Actor *candidate = 0;
    if (isVersusStage()) {
        candidate = (Actor *)(actor->playerIndex == 1 ? playerBodies[0] : playerBodies[1]);
        found = checkWallTarget(actor, candidate, heading);
    }
    if (!found) {
        for (i = 0; i < actorBodyCount; ++i) {
            candidate = (Actor *)actorBodies[i];
            found = checkWallTarget(actor, candidate, heading);
            if (found)
                break;
        }
    }
    return found;
}

// The first nearby target decides the result, even if it is behind the player.
int proneTargetAhead(Actor *actor)
{
    struct {
        float range;
        Actor *target;
        float reach;
        CollisionBody *body;
        float z, distance, angle;
        int i;
        float x, y;
    } s;
    s.reach = actor->radius + 35;
    for (s.i = 0; s.i < actorBodyCount; ++s.i) {
        s.body = actorBodies[s.i];
        if (!s.body)
            continue;
        if (s.body->category < 1000 || s.body->category >= 10000)
            continue;
        s.target = (Actor *)s.body;
        if (!(s.target->stateFlags & 0x400))
            continue;
        if (1.0f > s.body->health)
            continue;
        if (s.target->combatFlags & 0x4000)
            continue;
        s.y = s.body->position.y - actor->position.y;
        if (-90.0f > s.y || s.y > 50)
            continue;
        s.x = s.body->position.x - actor->position.x;
        s.z = s.body->position.z - actor->position.z;
        s.distance = s.x * s.x + s.z * s.z;
        s.range = s.reach + s.body->radius;
        s.range *= s.range;
        if (s.distance > s.range)
            continue;
        s.angle = relativeHitAngle(s.x, s.z, actor->lighting.rotation.y);
        return s.angle >= -1.0471976f && 1.0471976f >= s.angle;
    }
    return 0;
}

int tryProneAttack(Actor *actor)
{
    if (!proneTargetAhead(actor))
        return 0;
    setActorAction(actor, 61);
    return 1;
}

int tryJumpAttack(Actor *actor)
{
    if (!isPlayerActor(actor))
        return 0;
    if (tryAirStealthAttack(actor))
        return 1;
    return tryProneAttack(actor);
}
