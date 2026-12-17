#include "actor_events.h"
#include "bs00_actions.h"
#include "enemy.h"
#include "grab_action.h"
#include "stealth.h"

void damageHeldActor(Actor *actor, float damage)
{
    Actor *holder = actor->grabPartner;
    damageActor(actor, damage, holder);
}

#include "bs00_grab.inl"

void bs00Held(Actor *actor)
{
    Actor *holder = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4800200;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        actor->lighting.motionFlags |= 0x101;
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 190, 8);
        ++actor->phase;
        break;
    case 2:
        if (actor->lighting.frame == 68)
            damageHeldActor(actor, 10);
        if (actor->lighting.frame == 223)
            damageHeldActor(actor, 10);
        if (!(actor->flags & AnimationEnded))
            break;
        ++actor->phase;
    case 3:
        actor->stateFlags = 0x801000;
        actor->impact.downAnimation = 43;
        actor->impact.getUpAnimation = 44;
        actor->impact.knockedDown = 0;
        actor->impact.drift = 0;
        actor->impact.delay = 0;
        actor->enemyDelay = 20;
        releaseActorAnchors(actor);
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
        actor->phaseFrame = 0;
        ++actor->phase;
    case 4:
        switch (actor->type->character) {
        case 0: case 1: case 2:
            playerKnockdown(actor);
            break;
        default:
            enemyKnockdown(actor);
        }
    }
}
