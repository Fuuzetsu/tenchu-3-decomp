#include "actor_events.h"
#include "hit_action.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent proneHitEvents[] = {
    {15, FrameChooseSound, 30, 3566}, {-1, FrameEnd, ~0u, ~0u}
};

void proneHitAction(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    CollisionBody *body = damage->source;
    int anim, soft, cry;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        recoverEnemyAlert(actor);
        if (damage->drift != 0)
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, damage->drift);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        if (actor->health < 1)
            cry = -1;
        else {
            soft = ~body->damageFlags & 1;
            cry = soft ? 8 : 9;
        }
        if (!damage->knockedDown) {
            anim = 45;
            damage->getUpAnimation = 42;
        } else {
            anim = 46;
            damage->getUpAnimation = 44;
        }
        playHitAnimation(actor, body, anim, cry, 1, 0);
        vibrateAttacker(body);
        slowHitPair(actor, body);
        actor->flags |= ActorInEvent;
        ++actor->phase;
        actor->phaseFrame = 0;
        actor->enemyDelay = 0;
        return;
    case 1:
        switch (actor->phaseFrame) {
        case 0:
            playFrameEvents(actor, proneHitEvents);
        }
    }
    if (isPlayerActor(actor))
        playerKnockdown(actor);
    else
        enemyKnockdown(actor);
}
