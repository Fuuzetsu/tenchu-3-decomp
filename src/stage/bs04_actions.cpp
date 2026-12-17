#include "attack_target.h"
#include "bs04_actions.h"
#include "enemy_behavior.h"
#include "ground_effects.h"
#include "kim_to.h"
#include "linkage.h"
#include "replay_effects.h"
#include "screen.h"
#include "wind.h"

DATA_SECTION AttackWindow bs04SingleWindow = {};

#define START_ATTACK()                                \
    actor->stateFlags |= 0x100;                       \
    actor->flags |= 32;                               \
    actor->combatFlags |= InhibitPatrolAction

#define FINISH_ATTACK(recovery)                       \
    if (!(actor->flags & AnimationEnded))             \
        break;                                        \
    actor->stateFlags &= ~0x100;                      \
    actor->flags &= ~32;                              \
    actor->combatFlags &= ~InhibitPatrolAction;       \
    finishActorAction(actor, recovery)

void bs04Charge(Actor *actor)
{
    Vec4 point;
    switch (actor->phase) {
    case 0:
        START_ATTACK();
        beginGuard(actor);
        playActorAnimation(actor, 120, 8);
        actor->slideSpeed = 30;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        ++actor->phase;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 121, 8);
        actor->damage = 20;
        actor->impactTime = 20;
        playActorSound(26, actor);
        ++actor->phase;
        break;
    case 2:
        turnTowardTarget(actor);
        if (++actor->attack.step < (gameFlags & Timing50Hz ? 75 : 90))
            break;
        playActorSound(0xc74, actor);
        actor->attack.step = 0;
        ++actor->phase;
    case 3:
        if (!(actor->attack.timer % (gameFlags & Timing50Hz ? 4 : 5))) {
            jointPosition(&point, &actor->lighting, 2);
            createHitSpark(&point);
            jointPosition(&point, &actor->lighting, 3);
            createHitSpark(&point);
        }
        turnTowardTargetAtRate(actor, 0.03f);
        beginAttack(actor, actor->damage, 0x21080, 0x70000, actor->impactTime);
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        if (actor->flags & MovementBlocked) {
            if (++actor->attack.step > 10) {
                playActorAnimation(actor, 122, 0);
                endAttack(actor);
                ++actor->phase;
                break;
            }
        } else {
            actor->attack.step = 0;
        }
        if (actor->attack.timer++ < (gameFlags & Timing50Hz ? 25 : 30))
            break;
        endAttack(actor);
        playActorAnimation(actor, 122, 0);
        endGuard(actor);
        ++actor->phase;
    case 4:
        FINISH_ATTACK(50);
    }
}

void bs04Volley(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_ATTACK();
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        playActorSound(0xcac, actor);
        playActorAnimation(actor, 123, 8);
        ++actor->phase;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[11]);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorSound(0xcad, actor);
        playActorAnimation(actor, 124, 0);
        ++actor->phase;
    case 2:
        turnTowardTargetAtRate(actor, 0.1f);
        if (!(actor->attack.timer % 10)) {
            fireBs04Shot(actor, 15);
            fireBs04Shot(actor, 19);
        }
        if (actor->attack.timer++ < (gameFlags & Timing50Hz ? 50 : 60))
            break;
        ++actor->phase;
    case 3:
        playActorAnimation(actor, 125, 0);
        ++actor->phase;
    case 4:
        FINISH_ATTACK(52);
    }
}

void bs04Strike(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->attack.animation = 116;
        actor->attack.readInput = idleActor;
        actor->attack.nextWindow = 0;
        actor->attack.counters[3] = 0;
        actor->attack.counters[2] = 0;
        actor->attack.counters[1] = 0;
        actor->attack.counters[0] = 0;
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        actor->attack.holdTime = 0;
        actor->attack.blend = 10;
        actor->attack.nextWindow = &bs04SingleWindow;
        actor->attack.window = &bs04SingleWindow;
        actor->events = actor->type->eventLists[8];
        if (!isPlayerActor(actor))
            actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
    }
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}

void selectBs04Attack(Actor *actor)
{
    if ((actor->buttons & RightTrigger) && useDirectionalAttack(actor)) {
        actor->updateAction = bs04Volley;
        bs04Volley(actor);
    } else {
        actor->updateAction = bs04Strike;
        bs04Strike(actor);
    }
}

#define SPARK_INTERVAL (gameFlags & Timing50Hz ? 6 : 8)
#define WHIRL_SPARK()                               \
    copyVector(&point, &actor->lighting.origin);    \
    point.y = actor->position.y;                    \
    createHitSpark(&point)

void bs04Whirl(Actor *actor)
{
    Vec4 point;
    switch (actor->phase) {
    case 0:
        START_ATTACK();
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->attack.whirlPass = 0;
        playActorAnimation(actor, 117, 8);
        beginGuard(actor);
        ++actor->phase;
    case 1:
        if (actor->lighting.frame == 45)
            playActorSound(62, actor);
        if (actor->lighting.frame == 60)
            playActorSound(62, actor);
        if (actor->lighting.frame == 58)
            actor->enemyEffects[3] = createKimTo(&actor->lighting);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 118, 0);
        actor->damage = 5;
        actor->impactTime = 5;
        playActorSound(0xcae, actor);
        ++actor->phase;
    case 2:
        if (!(actor->lighting.frame % SPARK_INTERVAL)) {
            WHIRL_SPARK();
            if (!(actor->lighting.frame % (SPARK_INTERVAL * 2))) {
                point.y -= randomUnit() * 90 + 80;
                createGust(&point, randomUnit() * 3 + 6, 200, 12);
            }
        }
        if (!(actor->lighting.frame % 10))
            playActorSound(62, actor);
        turnTowardTarget(actor);
        if (!(actor->attack.step % 8))
            beginAttack(actor, actor->damage, 1, 0x70000, actor->impactTime);
        if (++actor->attack.step < (gameFlags & Timing50Hz ? 50 : 60))
            break;
        actor->attack.step = 0;
        actor->slideSpeed = gameFlags & Timing50Hz ? 24.0f : 20.0f;
        ++actor->phase;
    case 3:
        if (!(actor->lighting.frame % 10))
            playActorSound(62, actor);
        if (!(actor->attack.timer % 8))
            beginAttack(actor, actor->damage, 1, 0x70000, actor->impactTime);
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        if (!(actor->lighting.frame % SPARK_INTERVAL)) {
            WHIRL_SPARK();
        }
        if (actor->attack.timer++ < (gameFlags & Timing50Hz ? 25 : 30))
            break;
        actor->attack.timer = 0;
        if (++actor->attack.whirlPass < 2) {
            actor->phase = 2;
            break;
        }
        endAttack(actor);
        playActorAnimation(actor, 119, 0);
        endGuard(actor);
        ++actor->phase;
    case 4:
        playFrameEvents(actor, actor->type->eventLists[10]);
        if (actor->lighting.frame < 90 && !(actor->lighting.frame % SPARK_INTERVAL)) {
            WHIRL_SPARK();
        }
        if (actor->lighting.frame >= 90 && actor->enemyEffects[3]) {
            stopKimTo((KimTo *)actor->enemyEffects[3]);
            actor->enemyEffects[3] = 0;
        }
        FINISH_ATTACK(50);
    }
}
