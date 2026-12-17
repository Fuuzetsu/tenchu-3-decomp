#include "enemy.h"
#include "model_motion.h"

void refreshActorModel(ModelLighting *model);

void resetDefeatSource(Actor *actor)
{
    actor->lighting.motionFlags &= ~FixedTransform;
    actor->alertState = 8;
    playActorAnimation(actor, 0, 0);
    setActorAction(actor, 0);
    actor->lighting.motionFlags &= ~HoldFinalFrame;
}

void reviveEnemy(Actor *actor)
{
    actor->lighting.motionFlags &= ~FixedTransform;
    actor->health = actor->maxHealth;
    actor->alertState = 0;
    actor->combatFlags &= ~0x8000;
    unregisterFallenActor(actor);
    reattachActor(actor);
    actor->collisionFlags = 0;
    actor->bodyType = 2;
    playActorAnimation(actor, 12, 0);
    setActorAction(actor, 3);
    actor->lighting.motionFlags &= ~HoldFinalFrame;
    setAttachmentVisibility(&actor->lighting, 0, 0);
    actor->combatFlags &= ~0x40;
    actor->flags &= ~ActorInEvent;
    actor->hoverOffset = 100.0f;
    actor->retreatState = 0;
    refreshActorModel(&actor->lighting);
    actor->lighting.renderFlags &= ~0x80000000;
}

int playDefeatResponse(Actor *actor, int delay)
{
    int result = 0;
    switch (actor->behaviorPhase) {
    case 0:
        startDefeatShot(playerActors[0], actor, 49, 23);
        setActorAnchors(actor, 0);
        setActorAction(actor, 0);
        playActorAnimation(actor, 11, 10);
        actor->combatFlags |= 0x30000;
        actor->flags |= ActorInEvent;
        playModelChannel(&actor->lighting, 1, 4, 1);
        actor->lighting.motionFlags |= HoldFinalFrame;
        actor->behaviorTimer = 0;
        actor->effectTimer = 0;
        ++actor->behaviorPhase;
        if (enemyExitActions[actor->type->character])
            enemyExitActions[actor->type->character](actor);
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->lighting.motionFlags &= ~HoldFinalFrame;
        playActorAnimation(actor, 0, 8);
        ++actor->behaviorPhase;
        // Start counting the delay on the last animation frame.
    case 2:
        if (actor->behaviorTimer++ < delay)
            break;
        requestActorAction(playerActors[0], 1);
        pendingDefeatSource = 0;
        ++actor->behaviorPhase;
    }
    return result;
}
