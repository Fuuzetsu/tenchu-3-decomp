#include "stage.h"
#include "results.h"

float turnHeading(float heading, float angle)
{
    return wrapAngle(heading + angle);
}

void turnActor(Actor *actor, float angle)
{
    actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, angle);
}

void addActorMovement(Actor *actor, float heading, float distance)
{
    actor->movement.x -= sine(heading) * distance;
    actor->movement.z -= cosine(heading) * distance;
}

void scaleActorMovement(Actor *actor, float heading, float distance, float scale)
{
    if (actor->stateFlags & 0x200)
        distance *= scale;
    addActorMovement(actor, heading, distance);
}

void offsetActorMovement(Actor *actor, const Vec4 *offset)
{
    addPosition(&actor->movement, offset);
}

void beginAttack(Actor *actor, float damage, unsigned flags, unsigned mask, short impact)
{
    float multiplier = 1.0f;
    if (inStage9FinalPhase(actor))
        multiplier *= 5.0f;
    if (isPlayerActor(actor)) {
        if ((!actor->playerIndex && (inputCodes & MultiplyFirst)) ||
            (actor->playerIndex == 1 && (inputCodes & MultiplySecond)))
            multiplier *= 5.0f;
        if (inputCodes & BoostDamage)
            multiplier += 1000.0f;
        multiplier += missionStats[actor->playerIndex].stealthGauge * 0.02f;
    }
    if (actor->enrageTime > 0) {
        multiplier *= 1.25f;
        flags |= 0x400000;
    }
    if (actor->statusFlags & 2) {
        multiplier *= 2.4f;
        impact *= 3;
    }
    if (actor->statusFlags & 4)
        multiplier *= 1.5f;
    if (actor->statusFlags & 0x40)
        multiplier *= 1.25f;
    setAttackDamage(&actor->lighting, actor, mask, damage * multiplier, flags);
    actor->stateFlags |= 0x100;
    actor->flags |= AttackActive;
    actor->collisionFlags |= 4;
    // Repeated attacks can feed the previous 16-bit result back in.
    actor->impactTime = (unsigned)impact << 3;
    assignActorSerial(actor);
}

void endAttack(Actor *actor)
{
    setAttackMask(&actor->lighting, 0);
    actor->flags &= ~AttackActive;
    actor->damageFlags &= ~0x100000;
    actor->shape = 0;
    requestModelEffect(&actor->lighting, 0);
}

void beginGuard(Actor *actor)
{
    actor->flags |= GuardActive;
    actor->guardTime = actor->type->guardDuration << 3;
    actor->guardFrame = 0;
}

void endGuard(Actor *actor)
{
    actor->flags &= ~GuardActive;
}

void setJointAnchors(Actor *actor)
{
    if (actor->category == 5100) {
        jointPosition(&actor->anchorA, &actor->lighting, 1);
        copyVector(&actor->anchorB, &actor->lighting.position);
    } else {
        copyVector(&actor->anchorA, &actor->stagePosition);
        copyVector(&actor->anchorB, &actor->stagePosition);
    }
    actor->flags |= AnchorsSet;
}

void setAttachmentVisibility(ModelLighting *model, int visible, int alternate)
{
    unsigned flags = model->renderFlags & ~0x300000;
    if (!visible)
        flags |= 0x100000;
    if (alternate)
        flags |= 0x200000;
    model->renderFlags = flags;
}

void requestModelEffect(ModelLighting *model, int enable)
{
    unsigned flags = model->renderFlags;
    if (enable)
        flags |= 0x2000000;
    else
        flags |= 0x4000000;
    model->renderFlags = flags;
}

void requestAlternateEffect(ModelLighting *model, int enable)
{
    unsigned flags = model->renderFlags;
    if (enable)
        flags |= 0x8000000;
    else
        flags |= 0x10000000;
    model->renderFlags = flags;
}

void setAttackMask(ModelLighting *model, unsigned mask)
{
    if (mask) {
        model->renderFlags |= 0x1000000;
        model->renderFlags &= ~0xf0000;
        model->renderFlags |= (mask & 0xf0000) + 0x400000;
    } else {
        model->renderFlags &= ~0x400000;
    }
}

void setAttackDamage(ModelLighting *model, Actor *actor, unsigned mask, float damage, unsigned flags)
{
    if (mask) {
        model->renderFlags |= 0x1000000;
        model->renderFlags &= ~0xf0000;
        model->renderFlags |= (mask & 0xf0000) + 0x400000;
        actor->damage = damage;
        actor->damageFlags = flags;
    } else {
        model->renderFlags &= ~0x1400000;
    }
}
