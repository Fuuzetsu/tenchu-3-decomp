#include "enemy.h"
#include "fade.h"
#include "linkage.h"

DATA_SECTION Vec4 sightOrigin = {};

// These traces temporarily use the collision body's position as
// the observer's eye. The saved point is shared across all actors.
void saveSightOrigin(const Vec4 *position)
{
    sightOrigin.x = position->x;
    sightOrigin.y = position->y;
    sightOrigin.z = position->z;
    sightOrigin.w = position->w;
}

void restoreSightOrigin(Vec4 *position)
{
    position->x = sightOrigin.x;
    position->y = sightOrigin.y;
    position->z = sightOrigin.z;
    position->w = sightOrigin.w;
}

int canSeeActor(float *distance, Actor *actor, Actor *target, unsigned previous)
{
    struct {
        CollisionResult hit;
        float range, rangeScale;
        Vec4 point;
        float verticalScale, yaw, distance;
        int passed;
        Actor *eye;
        Vec4 delta, squares;
        unsigned state;
        float horizontalScale, pitch;
    } s;
    s.eye = actor;
    s.distance = 0.0f;
    s.range = 0.0f;
    s.rangeScale = 0.0f;
    s.verticalScale = 0.0f;
    s.horizontalScale = 0.0f;
    s.yaw = 0.0f;
    s.pitch = 0.0f;
    s.passed = 0;
    if (screenFadeAlpha == 128)
        return 0;
    // Previous sightings and a full alert bypass the angular tests.
    if (previous || (stageActors.alertLevel & 8))
        s.passed = 3;
    saveSightOrigin(&s.eye->position);
    copyVector(&s.eye->position, &actor->stagePosition);
    setOrigin(&s.delta);
    setOrigin(&s.squares);
    s.eye->position.y = s.eye->height * 0.9f + s.eye->position.y;
    s.eye->position.w = 1.0f;
    switch (actor->type->character) {
    case 67: case 68: case 69: case 70:
        s.eye->position.y -= 20.0f;
    }
    jointPosition(&s.point, &target->lighting, 9);
    s.point.w = 1.0f;
    s.state = actorState(target);
    if (s.state & 0x200000) {
        s.point.x -= sine(target->lighting.rotation.y) * 25.0f;
        s.point.z -= cosine(target->lighting.rotation.y) * 25.0f;
    }
    subtractPosition(&s.delta, &s.point, &s.eye->position);
    squareActorDelta(&s.squares, &s.delta);
    s.distance = length(&s.delta);
    s.range = actor->type->sightRange;
    if (stageActors.alertLevel & 8) {
        s.rangeScale = 1.1f;
        s.verticalScale = 2.0f;
        s.horizontalScale = 1.2f;
    } else {
        s.rangeScale = s.verticalScale = s.horizontalScale = 1.0f;
        if (s.state & 32)
            s.range = 0.0f;
        else if (s.state & 0x800)
            s.range = 0.0f;
        else if (s.state & 2)
            s.range *= 2.0f / 3.0f;
        else if (s.state & 0x200000)
            s.range *= 2.0f / 3.0f;
        else if (s.state & 4)
            s.range *= 0.8f;
        else if (s.state & 8)
            s.range *= 0.75f;
        if (s.state & 0x200)
            s.range *= 0.8f;
    }
    if ((target->combatFlags & InLightVolume) || (actor->combatFlags & InLightVolume)) {
        // Retail scales the range twice but the horizontal angle only once.
        s.range *= 0.3f;
        s.rangeScale *= 0.3f;
        s.horizontalScale *= 0.3f;
    }
    s.range *= s.rangeScale;
    if (s.distance < s.range) {
        s.passed |= 4;
        if (!(s.passed & 3)) {
            s.yaw = relativeAngle(s.delta.x, s.delta.z, s.eye->rotation.y + 3.1415927f);
            s.pitch = headingXZ(s.delta.y, squareRoot(s.squares.x + s.squares.z));
            if (s.distance < 200.0f) {
                s.horizontalScale *= 1.5f;
                s.verticalScale *= 1.5f;
            }
            if (absoluteValue(s.yaw) < s.horizontalScale * actor->type->horizontalFov)
                s.passed |= 1;
            if (absoluteValue(s.pitch) < s.verticalScale * actor->type->verticalFov)
                s.passed |= 2;
        }
    }
    *distance = s.distance;
    actor->combatFlags &= ~IgnoreTarget;
    if (defeatState(target) != 1) {
        actor->combatFlags |= IgnoreTarget;
        s.passed = 0;
    } else if (!(missionFlags & 2)) {
        switch (actorEffectLevel(target)) {
        case 2:
            actor->combatFlags |= IgnoreTarget;
            s.passed = 0;
            break;
        case 1:
            if (actor->type->category != 5100) {
                actor->combatFlags |= IgnoreTarget;
                s.passed = 0;
            }
            break;
        case 3:
            if (!(actor->alertState & 2) && !(actor->alertState & 8)) {
                actor->combatFlags |= IgnoreTarget;
                s.passed = 0;
            }
        }
    }
    if (s.passed != 7) {
        s.passed = 0;
    } else {
        s.delta.w = 0.0f;
        if (clipActorPath(s.eye, &s.delta, 0, ~16u, 0x4010)) {
            s.passed = 0;
        } else if (traceFirstInGroups(s.eye, &s.delta, &s.hit, ~16u, 0x4010)) {
            if (s.hit.count)
                s.passed = 0;
        } else {
            s.passed = 1;
        }
    }
    restoreSightOrigin(&s.eye->position);
    return s.passed;
}
