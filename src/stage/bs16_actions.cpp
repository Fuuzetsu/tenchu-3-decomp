#include "bs16_actions.h"
#include "camera_control.h"
#include "cut_actions.h"
#include "enemy.h"
#include "poison_effect.h"
#include "replay_effects.h"
#include "screen.h"

#define START_STRIKE()                           \
    actor->stateFlags |= 0x100;                  \
    actor->flags |= 32;                          \
    actor->combatFlags |= InhibitPatrolAction

#define END_STRIKE(blend)                             \
    if (!(actor->flags & AnimationEnded))              \
        break;                                        \
    actor->stateFlags &= ~0x100;                       \
    actor->flags &= ~32;                               \
    actor->combatFlags &= ~InhibitPatrolAction;         \
    releaseActorAnchors(actor);                        \
    finishActorAction(actor, blend)

void bs16Quake(Actor *actor)
{
    int i;
    switch (actor->phase) {
    case 0:
        START_STRIKE();
        actor->attack.timer = 0;
        playActorAnimation(actor, 121, 8);
        setActorAnchors(actor, 0);
        ++actor->phase;
    case 1:
        if (actor->lighting.frame == 2)
            playActorSound(0xd7b, actor);
        if (actor->lighting.frame == 28)
            playActorSound(33, actor);
        if (actor->lighting.frame == 47)
            playActorSound(0xd86, actor);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 122, 0);
        ++actor->phase;
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 123, 0);
        createQuakePulse(actor);
        if (!(gameFlags & SplitScreen)) {
            i = 0;
            do {
                createCurvingRocks(actor, i * 2.0943952f);
                ++i;
            } while (i < 3);
        }
        createCutWave(&actor->position);
        shakeCamera(-1, 2, 0, &actor->position);
        ++actor->phase;
    case 3:
        if (++actor->attack.timer < (gameFlags & Timing50Hz ? 66 : 80))
            break;
        playActorAnimation(actor, 124, 0);
        ++actor->phase;
    case 4:
        END_STRIKE(70);
    }
}

void bs16GuardRush(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_STRIKE();
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 119, 8);
        beginGuard(actor);
        ++actor->phase;
    case 1:
        if (actor->lighting.frame == 2)
            playActorSound(0xd7b, actor);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 120, 0);
        endGuard(actor);
        actor->slideSpeed = 60;
        ++actor->phase;
    case 2:
        if (actor->lighting.frame >= 14 && actor->lighting.frame <= 24) {
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
            actor->slideSpeed *= 0.95f;
        }
        playFrameEvents(actor, actor->type->eventLists[7]);
        END_STRIKE(70);
    }
}

void bs17Poison(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_STRIKE();
        actor->attack.timer = 0;
        playActorAnimation(actor, 119, 8);
        playActorSound(0xd79, actor);
        beginGuard(actor);
        ++actor->phase;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        endGuard(actor);
        playActorAnimation(actor, 120, 0);
        actor->enemyEffects[3] = createPoison(&actor->lighting, gameFlags & Timing50Hz ? 50 : 60);
        playActorSound(0xd83, actor);
        ++actor->phase;
    case 2:
        turnTowardTarget(actor);
        if (!(actor->attack.timer % 16))
            launchPoison(actor);
        if (++actor->attack.timer < (gameFlags & Timing50Hz ? 50 : 60))
            break;
        playActorAnimation(actor, 121, 0);
        stopPoison((PoisonCloud *)actor->enemyEffects[3]);
        actor->enemyEffects[3] = 0;
        ++actor->phase;
    case 3:
        END_STRIKE(70);
    }
}

void bs17Rush(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_STRIKE();
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        actor->slideSpeed = 6.8f;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 122, 6);
        ++actor->phase;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[15]);
        if (!(actor->flags & AnimationEnded))
            break;
        releaseActorAnchors(actor);
        playActorAnimation(actor, 123, 0);
        ++actor->phase;
    case 2:
        turnTowardTarget(actor);
        if (actor->lighting.frame == 0)
            playActorSound(0xd89, actor);
        playFrameEvents(actor, actor->type->eventLists[11]);
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        if (++actor->attack.timer < (gameFlags & Timing50Hz ? 100 : 120))
            break;
        playActorAnimation(actor, 124, 0);
        ++actor->phase;
    case 3:
        END_STRIKE(52);
    }
}
