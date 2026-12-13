#include "actor_events.h"
#include "hit_action.h"
#include "screen.h"

void trappedAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->stateFlags = 0x1000;
        if (actor->flags & AnchorsSet)
            releaseHorizontalAnchors(actor);
        endAttack(actor);
        if ((actor->combatFlags & 0x8000) && actor->lighting.modelId != 15)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        playHitAnimation(actor, actor->impact.source, 54, 8, 24, 4);
        actor->flags |= 32;
        actor->lighting.motionFlags &= ~1;
        actor->flags &= ~ActorInEvent;
        actor->impact.reactionDelay = 0;
        actor->impact.delay = 0;
        actor->trapTime = (gameFlags & Timing50Hz ? 50 : 60) * 6;
        ++actor->phase;
        break;
    case 1:
        if (isPlayerActor(actor))
            actor->trapTime -= actor->pressedButtons ? 5 : 1;
        else
            actor->trapTime -= 2;
        ++actor->impact.delay;
        if (!(actor->impact.delay % (gameFlags & Timing50Hz ? 85 : 100)))
            playActorVoice(actor, 8);
        if (actor->trapTime <= 0) {
            resetActorAction(actor, 4, 4);
            playModelChannel(&actor->lighting, 1, 2, 1);
        }
    }
}
