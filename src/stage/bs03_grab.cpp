#include "bs03_actions.h"
#include "camera_control.h"
#include "enemy.h"
#include "grab_action.h"
#include "ground_effects.h"
#include "stealth.h"

#include "bs03_throw.inl"

void bs03Capture(Actor *actor)
{
    Actor *other = actor->shotSubject;
    Vec4 dust;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        actor->cameraMode = 49;
        actor->shotId = 32;
        endAttack(actor);
        releaseActorAnchors(actor);
        playActorAnimation(actor, 86, 8);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, bs03CaptureEvents);
        if (actor->lighting.frame == 398) {
            jointPosition(&dust, &actor->lighting, 29);
            createColoredDust(&dust, 0x303030);
            jointPosition(&dust, &actor->lighting, 24);
            createColoredDust(&dust, 0x303030);
        }
        if (other->action != 39)
            actor->phase = 100;
        if (!(actor->flags & AnimationEnded))
            break;
        actor->phase = 100;
    case 100:
        unpairActors(actor);
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~32;
        finishActorAction(actor, 59);
    }
}

void bs03CaptureVictim(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    actor->lighting.viewDetail[1] = 0;
    actor->lighting.viewDetail[0] = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 64;
        actor->flags |= 0x25a0;
        actor->combatFlags |= 64;
        actor->preAction = actor->postAction = idleActor;
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        actor->shotId = 34;
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x101;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 87, 8);
        ++actor->phase;
        break;
    case 2:
        if (holder->phase == 1 && holder->action != 38) {
            actor->phase = 100;
            break;
        }
        if (actor->lighting.frame == 480)
            spawnMaterialEffect(actor, &actor->position);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->cameraMode = 0;
        LAND_ON_SIDE(43, 44, 1.5707964f, 60);
    case 3:
        RECOVER();
        break;
    case 100:
        BREAK_FREE(0);
    }
}
