#include "actor_events.h"
#include "bs16_actions.h"
#include "enemy.h"
#include "grab_action.h"
#include "stealth.h"

#define BS16_GRAB
#include "bs00_grab.inl"
#undef BS16_GRAB

void bs16Held(Actor *actor)
{
    Actor *holder = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4800200;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x101;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 190, 8);
        ++actor->phase;
        break;
    case 2:
        if (actor->lighting.frame > 87 && actor->lighting.frame < 115 && !(actor->lighting.frame % 2))
            damageHeldActor(actor, 2);
        if (!(actor->flags & AnimationEnded))
            break;
        ++actor->phase;
    case 3:
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, -1.5707964f);
        actor->damageFlags = 0;
        actor->shotTarget->damageFlags = 0;
        setActorAction(actor, 81);
    }
}
