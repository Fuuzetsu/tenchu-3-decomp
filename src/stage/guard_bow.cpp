#include "actor_events.h"
#include "guard_stance.h"
#include "knockdown.h"
#include "weapon_effects.h"

void guardBow(Actor *actor)
{
    int onTarget, anim = 0;
    float delta;
    if (actor->phase < 10)
        approachEnemyHeading(actor, 1.0471976f);

    switch (actor->phase) {
    case 0:
        actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
        actor->combatFlags |= InhibitPatrolAction | MovementChanging;
        actor->phase = actor->attackVariant;
        if (!actor->attackVariant) {
            if (absoluteValue(actor->enemyTarget->position.y - actor->position.y) >= 200.0f)
                actor->phase = 50;
            else
                ++actor->phase;
        }
        break;
    case 1:
        actor->phaseFrame = 0;
        anim = 120;
        playActorAnimation(actor, anim, 0);
        ++actor->phase;
        // Nock the first arrow immediately.
    case 2: {
        onTarget = facingTarget(actor, 1.0471976f);
        WeaponEffect *arrow = allocateWeaponEffect(23, 7, &actor->lighting, actor);
        if (onTarget) {
            jointPosition(&arrow->target, &actor->enemyTarget->lighting, 1);
            arrow->flags |= 2;
        }
        ++actor->phase;
        break;
    }
    case 3:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 121, 0);
            playActorSound(3003, actor);
            ++actor->phase;
        }
        break;
    case 4:
        if (actor->lighting.frame >= 30) {
            actor->lighting.renderFlags |= 0x20000000;
            ++actor->phase;
        }
        break;
    case 5:
        if (actor->flags & AnimationEnded) {
            if (actor->phaseFrame++ < 3 && randomBelow(5) < 3) {
                ++actor->phase;
                break;
            }
            finishActorAction(actor, 69);
            actor->combatFlags &= ~InhibitPatrolAction;
            actor->flags &= ~AnchorsSet;
        }
        break;
    case 6: {
        onTarget = facingTarget(actor, 1.0471976f);
        playActorAnimation(actor, 121, 0);
        WeaponEffect *arrow = allocateWeaponEffect(23, 7, &actor->lighting, actor);
        if (onTarget) {
            copyVector(&arrow->target, &actor->enemyTarget->position);
            arrow->target.y -= 80.0f;
            arrow->flags |= 2;
        }
        playActorSound(3003, actor);
        actor->phase = 4;
        break;
    }
    case 50:
        actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
        delta = actor->position.y - actor->enemyTarget->position.y;
        if (delta < -200.0f)
            anim = 118;
        else if (delta > 150.0f)
            anim = 117;
        else
            anim = 116;
        playActorAnimation(actor, anim, 10);
        ++actor->phase;
        break;
    case 51:
        onTarget = facingTarget(actor, 1.0471976f);
        if (actor->lighting.frame >= 13) {
            WeaponEffect *arrow = allocateWeaponEffect(23, 7, &actor->lighting, actor);
            if (onTarget) {
                copyVector(&arrow->target, &actor->enemyTarget->position);
                arrow->target.y -= 80.0f;
                arrow->flags |= 2;
            }
            ++actor->phase;
        }
        break;
    case 52:
        if (actor->lighting.frame >= 44) {
            playActorSound(3003, actor);
            ++actor->phase;
        }
        break;
    case 53:
        if (actor->lighting.frame >= 84) {
            actor->lighting.renderFlags |= 0x20000000;
            actor->phase = 1000;
        }
        break;
    case 100:
        actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
        anim = 119;
        actor->attack.holdTime = 0;
        actor->lighting.motionFlags |= 1;
        actor->flags |= AnchorsSet;
        playActorAnimation(actor, anim, 10);
        actor->phase = 999;
        break;
    case 999:
        playFrameEvents(actor, actor->type->eventLists[8]);
        // Fall through to the shared recovery.
    case 1000:
        if (actor->flags & AnimationEnded) {
            finishActorAction(actor, 69);
            actor->combatFlags &= ~InhibitPatrolAction;
            actor->flags &= ~AnchorsSet;
        }
    }
}
