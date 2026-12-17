#include "enemy.h"

// Collision queries share the observer's body. Both tests restore
// the original position before returning, including after a hit.
int canSeeObject(Actor *actor, CollisionBody *object)
{
    CollisionResult contact;
    Vec4 line, target;
    int clear = 0;
    saveSightOrigin(&actor->position);
    jointPosition(&actor->position, &actor->lighting, 9);
    target = object->position;
    target.y -= 10.0f;
    subtractPosition(&line, &target, &actor->position);
    line.w = 1.0f;
    if (!clipActorPath(actor, &line, 0, ~16u, 16) && !traceFirstInGroups(actor, &line, &contact, ~16u, 16))
        clear = 1;
    restoreSightOrigin(&actor->position);
    return clear;
}

int canSeePoint(Actor *actor, const Vec4 *point)
{
    CollisionResult contact;
    Vec4 line, target;
    int clear = 0;
    saveSightOrigin(&actor->position);
    jointPosition(&actor->position, &actor->lighting, 11);
    target = *point;
    target.y -= 10.0f;
    subtractPosition(&line, &target, &actor->position);
    line.w = 1.0f;
    if (!clipActorPath(actor, &line, 0, ~16u, 16) && !traceFirstInGroups(actor, &line, &contact, ~16u, 16))
        clear = 1;
    if (!clear) {
        target.y -= 150.0f;
        subtractPosition(&line, &target, &actor->position);
        line.w = 1.0f;
        if (!clipActorPath(actor, &line, 0, ~16u, 16) && !traceFirstInGroups(actor, &line, &contact, ~16u, 16))
            clear = 1;
    }
    restoreSightOrigin(&actor->position);
    return clear;
}

int checkForwardPath(Actor *actor, float distance, Vec4 *hit)
{
    CollisionResult contact;
    Actor *subject = actor;
    int blocked = 0;
    Vec4 impactPoint, delta;
    saveSightOrigin(&subject->position);
    zeroVector(&delta);
    subject->position.y = subject->height * 0.9f + subject->position.y;
    delta.x = -sine(subject->rotation.y) * distance;
    delta.z = -cosine(subject->rotation.y) * distance;
    if (clipActorPath(subject, &delta, &impactPoint, ~16u, 16)) {
        blocked = 1;
        actor->combatFlags |= ForwardPathBlocked;
        if (hit)
            copyVector(hit, &impactPoint);
    } else if (traceBody(subject, &delta, &contact, ~16u, 16)) {
        if (contact.count) {
            blocked = 2;
            actor->combatFlags |= ForwardPathBlocked;
            if (hit)
                copyVector(hit, &contact.point);
        } else {
            blocked = 0;
            actor->combatFlags &= ~ForwardPathBlocked;
        }
    }
    restoreSightOrigin(&subject->position);
    return blocked;
}
