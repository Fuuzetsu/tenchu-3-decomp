#include "stealth.h"
#include "character.h"
#include "screen.h"
#include "terrain.h"

int stealthModelClass(Actor *actor)
{
    switch (actor->lighting.modelId) {
    case 29: case 32: case 36: case 37: case 39: case 40: case 42:
    case 45: case 46: case 52: case 53: case 54: case 59: case 61:
    case 62: case 104: case 105:
        return 1;
    case 2: case 6:
        if (!(gameFlags & SplitScreen))
            return 0;
        return 1;
    case 41: case 43: case 44: case 47: case 48: case 49:
    case 50: case 55: case 56: case 57: case 58:
        return 2;
    case 69: case 70:
        return 3;
    case 35:
        if (currentStage != 2 || playerActors[0]->type->character != Rikimaru)
            return 1;
    }
    return 0;
}

int classifyStealthAttack(Actor *target, Actor *attacker)
{
    Actor *subject = target;
    float offsetY;
    int style = NoStealthAttack;
    float distance, angle;
    Vec4 origin, delta2, diff;
    if (subject->alertState == 16)
        return style;
    if (subject->stateFlags & 0x604)
        return style;
    if (stealthModelClass(target) != 1)
        return style;
    if (subject->combatFlags & 0x8000)
        return style;
    if (stageActors.alertLevel < 8) {
        if (actorState(attacker) & 0x200) {
            copyVector(&origin, &attacker->position);
            style = checkAerialAttack(subject, attacker);
            copyVector(&attacker->position, &origin);
        } else {
            offsetY = absoluteValue(target->position.y - attacker->position.y);
            if (offsetY < 60.0f) {
                subtractPosition(&diff, &attacker->position, &target->position);
                squareActorDelta(&delta2, &diff);
                distance = length(&diff);
                if (distance <= 175.0f) {
                    angle = relativeAngle(0.0f - diff.x, 0.0f - diff.z, attacker->rotation.y + 3.1415927f);
                    if (absoluteValue(angle) < 1.5707964f) {
                        if (offsetY < 10.0f) {
                            if (!actorSightBlocked(attacker, target, 0)) {
                                angle = relativeAngle(diff.x, diff.z, target->rotation.y + 3.1415927f);
                                if (absoluteValue(angle) < 1.0471976f)
                                    style = FromBehind;
                                else if (absoluteValue(angle) > 2.0943952f)
                                    style = FromFront;
                                else if (angle < 0.0f)
                                    style = FromLeft;
                                else
                                    style = FromRight;
                            }
                        } else {
                            if (!actorSightBlocked(attacker, target, 4))
                                style = AcrossStep;
                        }
                    }
                }
            }
        }
    }
    return style;
}

int checkAerialAttack(Actor *target, Actor *attacker)
{
    struct {
        float distance;
        int sightMode, style;
        Vec4 delta;
        float direction;
        CollisionResult hit;
        Vec4 squared;
        float gap;
        Vec4 descent;
        int contact;
    } s;
    float angle;

    s.descent.x = 0.0f;
    s.descent.y = 15.0f;
    s.descent.z = 0.0f;
    s.descent.w = 1.0f;
    s.style = NoStealthAttack;
    s.distance = attacker->stagePosition.y - target->stagePosition.y;
    if (!(s.distance < 60.0f && s.distance >= -250.0f))
        return NoStealthAttack;
    subtractPosition(&s.delta, &attacker->stagePosition, &target->stagePosition);
    s.delta.y = 0.0f;
    squareActorDelta(&s.squared, &s.delta);
    s.distance = length(&s.delta);
    if (s.distance > 175.0f)
        return NoStealthAttack;

    s.direction = (attacker->flags & 0x400000) ? attacker->lighting.rotation.y :
                  wrapAngle(attacker->lighting.rotation.y + 3.1415927f);
    angle = relativeAngle(0.0f - s.delta.x, 0.0f - s.delta.z, s.direction);
    if (!(absoluteValue(angle) < 1.0471976f))
        return NoStealthAttack;

    // Probe for a landing spot just outside the two body radii.
    s.distance = target->radius + attacker->radius + 5.0f;
    s.direction = headingXZ(attacker->stagePosition.x - target->stagePosition.x,
                            attacker->stagePosition.z - target->stagePosition.z);
    attacker->position.x = target->stagePosition.x + sine(s.direction) * s.distance;
    attacker->position.z = target->stagePosition.z + cosine(s.direction) * s.distance;
    attacker->position.y = target->stagePosition.y - 10.0f;
    attacker->position.w = 1.0f;
    s.contact = testBodyContacts(attacker, &s.descent, &s.hit, 0x20000, 0);
    if (s.contact & 1) {
        s.style = FromAbove;
    } else {
        addPosition(&attacker->position, &s.descent);
        s.gap = absoluteValue(terrainHeight(&attacker->position) - target->stagePosition.y);
        if (s.gap < 10.0f)
            s.style = FromAbove;
    }
    if (s.style == FromAbove) {
        switch (attacker->type->appearance) {
        case 5: case 6: case 8: case 9:
            s.sightMode = 3;
            break;
        default:
            s.sightMode = 2;
            break;
        }
        if (!actorSightBlocked(attacker, target, s.sightMode))
            return FromAbove;
    } else {
        if (!actorSightBlocked(attacker, target, 4))
            return AcrossStep;
    }
    return NoStealthAttack;
}
