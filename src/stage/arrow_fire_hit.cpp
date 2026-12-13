#include "arrow_fire.h"
#include "enemy.h"
#include "hit_action.h"
#include "screen.h"

void fireArrowHitAction(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    CollisionBody *body = damage->source;
    int location = 0;
    int bone = 1;
    int anim, cry;
    switch (actor->phase) {
    case 0:
        beginStandingHit(actor);
        cry = 9;
        if (actor->stagePosition.y - 30 > body->segmentEnd.y)
            location = 1;
        if (actor->combatFlags & 0x40000000)
            location |= 2;
        switch (location) {
        default:
            bone = 9;
            anim = 34;
            break;
        case 2:
            bone = 20;
            anim = 33;
            break;
        case 3:
            bone = 9;
            anim = 32;
        }
        playHitAnimation(actor, body, anim, cry, bone, 0);
        startArrowFire(&actor->lighting, 3, 0);
        actor->impact.reactionDelay = gameFlags & Timing50Hz ? 8 : 10;
        recoverEnemyAlert(actor);
        ++actor->phase;
        break;
    case 1:
        if (--actor->impact.reactionDelay <= 0) {
            ++actor->phase;
            if (actor->combatFlags & 0x8000)
                actor->combatFlags |= TargetVisible;
        }
        break;
    case 2:
        if (actor->flags & AnimationEnded) {
            releaseActorAnchors(actor);
            playActorAnimation(actor, 215, 6);
            ++actor->phase;
        }
        break;
    case 3:
        if (actor->flags & AnimationEnded) {
            actor->stateFlags &= ~0x1000;
            releaseActorAnchors(actor);
            finishActorAction(actor, 79);
            recoverEnemyAlert(actor);
        }
    }
}
