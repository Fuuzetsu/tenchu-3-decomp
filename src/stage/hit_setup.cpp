#include "enemy.h"
#include "hit_action.h"
#include "screen.h"

void beginStandingHit(Actor *actor)
{
    setActorBehavior(actor, 6);
    actor->stateFlags = 0x1000;
    actor->cameraMode = 0;
    actor->lighting.renderFlags |= 0x40000000;
    if (actor->flags & AnchorsSet)
        releaseHorizontalAnchors(actor);
    if (actor->flags & 0x400000) {
        turnActor(actor, 3.1415927f);
        actor->flags &= ~0x400000;
    }
    actor->flags |= 32;
    setActorAnchors(actor, 0);
    actor->flags &= 0x7de6f0bf;
    actor->lighting.motionFlags &= ~1;
    actor->lighting.renderFlags &= ~0x60000;
    actor->combatFlags &= ~64;
    if (actor->combatFlags & 0x8000) {
        if (actor->lighting.modelId != 15)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        endAttack(actor);
    }
    actor->impact.impactFrame = 0;
    actor->impact.drift = 0;
    actor->impact.reactionDelay = gameFlags & Timing50Hz ? 12 : 15;
    actor->preAction = actor->postAction = idleActor;
    recoverEnemyAlert(actor);
    endGuard(actor);
}

void beginFallingHit(Actor *actor)
{
    setActorBehavior(actor, 6);
    actor->stateFlags = 0x801200;
    actor->cameraMode = 0;
    actor->lighting.renderFlags |= 0x40000000;
    if (actor->flags & AnchorsSet)
        releaseActorAnchors(actor);
    if (actor->flags & 0x400000) {
        turnActor(actor, 3.1415927f);
        actor->flags &= ~0x400000;
    }
    actor->flags &= ~0x21f1f40;
    actor->flags |= 0x20a0;
    if (actor->combatFlags & 0x8000) {
        if (actor->lighting.modelId != 15)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        endAttack(actor);
    }
    actor->flags |= 32;
    actor->lighting.motionFlags |= 1;
    actor->lighting.renderFlags &= ~0x60000;
    actor->preAction = actor->postAction = idleActor;
    actor->speedDecay = 0;
    actor->dropSpeed = 7.7f;
    actor->impact.reactionDelay = 0;
    recoverEnemyAlert(actor);
    endGuard(actor);
}
