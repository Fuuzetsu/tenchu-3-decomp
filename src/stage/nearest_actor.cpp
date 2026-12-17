#include "attack_target.h"
#include "body_list.h"
#include "revival.h"
#include "screen.h"

Actor *closerLivingActor(CollisionBody *body, const Vec4 *point, float *bestSquared)
{
    Actor *best = 0;
    float distance;
    if (!body)
        return 0;
    if (!actorDamageCategory(body->category))
        return 0;
    if (((Actor *)body)->type->character == 10)
        return 0;
    if (body->health < 1)
        return 0;
    distance = distanceSquared(&body->position, point);
    if (*bestSquared > distance) {
        best = (Actor *)body;
        *bestSquared = distance;
    }
    return best;
}

Actor *nearestLivingActor(const Vec4 *point, float limitSquared)
{
    struct {
        Actor *candidate, *best;
        int i;
        float distance;
    } s;
    s.best = 0;
    s.distance = limitSquared;
    s.best = closerLivingActor(playerBodies[0], point, &s.distance);
    if (gameFlags & SplitScreen) {
        s.candidate = closerLivingActor(playerBodies[1], point, &s.distance);
        if (s.candidate)
            s.best = s.candidate;
    }
    for (s.i = 0; s.i < actorBodyCount; ++s.i) {
        s.candidate = closerLivingActor(actorBodies[s.i], point, &s.distance);
        if (s.candidate)
            s.best = s.candidate;
    }
    return s.best;
}
