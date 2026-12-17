#include "actor_events.h"
#include "actor_movement.h"
#include "bs00_actions.h"
#include "enemy.h"
#include "linkage.h"
#include "magic_spark.h"
#include "screen.h"

DATA_SECTION Vec4 bs00WarpPoints[][8] = {
    {
        {1500, -1000, -2080, 1}, {1033, -1000, -1818, 1},
        {920, -1016, -1331, 1}, {1199, -1030, -818, 1},
        {1768, -1030, -818, 1}, {2077, -1022, -1276, 1},
        {2068, -1000, -1873, 1}, {1500, -1030, -818, 1}
    }
};

void bs00Warp(Actor *actor)
{
    WarpMotion *action = &actor->warp;
    float chosenDistance, candidate;
    int index;
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 0x2820;
        actor->combatFlags |= 0x10040;
        action->point = randomInt() & 7;
        action->group = 0;
        playActorAnimation(actor, 125, 8);
        playActorSound(0xd6a, actor);
        playActorSound(0xd5c, actor);
        startMagicWarp(&actor->lighting);
        ++actor->phase;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        if (currentStage == 9) {
            // The random point supplies a lower bound. Take the first
            // strictly farther point if one exists.
            chosenDistance = horizontalDistanceSquared(&actor->position, &bs00WarpPoints[action->group][action->point]);
            index = 0;
            do {
                candidate = horizontalDistanceSquared(&actor->position, &bs00WarpPoints[action->group][index]);
                if (candidate > chosenDistance)
                    goto found;
                ++index;
            } while (index < 8);
            index = action->point;
found:
            if (index >= 8)
                index = 0;
            copyVector(&actor->position, &bs00WarpPoints[action->group][index]);
            alignActorToBody(actor);
        }
        playActorAnimation(actor, 126, 8);
        playActorSound(0xd5d, actor);
        actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
        ++actor->phase;
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~0x2820;
        actor->combatFlags &= ~0x10040;
        releaseActorAnchors(actor);
        finishActorAction(actor, 70);
    }
}

#define BEGIN_SPELL(clip, flagsToSet)                  \
    actor->stateFlags |= 0x100;                        \
    actor->flags |= flagsToSet;                        \
    actor->combatFlags |= InhibitPatrolAction;          \
    actor->attack.timer = 0;                           \
    actor->attack.step = 0;                            \
    actor->phaseFrame = 0;                             \
    playActorAnimation(actor, clip, 8);                \
    ++actor->phase

#define FINISH_SPELL()                                 \
    if (!(actor->flags & AnimationEnded))              \
        break;                                        \
    actor->stateFlags &= ~0x100;                       \
    actor->flags &= ~32;                               \
    actor->combatFlags &= ~InhibitPatrolAction;         \
    finishActorAction(actor, 52)

#define FAN_START_DEGREES (-45.0f)

void bs00IceFan(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        BEGIN_SPELL(116, 32);
    case 1:
        if (actor->lighting.frame == 6)
            playActorSound(48, actor);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 117, 0);
        ++actor->phase;
    case 2:
        turnTowardTarget(actor);
        if (++actor->attack.timer < (gameFlags & Timing50Hz ? 12 : 15))
            break;
        playActorAnimation(actor, 118, 0);
        playActorSound(0xd68, actor);
        ++actor->phase;
    case 3:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 119, 0);
        ++actor->phase;
        break;
    case 4:
        if (!(actor->lighting.frame % 5) && actor->attack.step < 5) {
            castBs00Spell(actor, IceShot, wrapAngle((actor->attack.step * 22.5f + FAN_START_DEGREES) * 0.017453292f
                                                    + actor->lighting.rotation.y));
            ++actor->attack.step;
        }
        FINISH_SPELL();
    }
}

void bs00Rocks(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        BEGIN_SPELL(120, 32);
    case 1:
        if (actor->lighting.frame == 4)
            playActorSound(33, actor);
        if (actor->lighting.frame == 41)
            playActorSound(0xd88, actor);
        turnTowardTarget(actor);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 121, 0);
        castBs00Spell(actor, RockWave, actor->lighting.rotation.y);
        playActorSound(0xd67, actor);
        ++actor->phase;
    case 2:
        if (++actor->attack.timer < (gameFlags & Timing50Hz ? 75 : 90))
            break;
        playActorAnimation(actor, 122, 0);
        ++actor->phase;
    case 3:
        FINISH_SPELL();
    }
}

void bs00Thunder(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        BEGIN_SPELL(123, 0x2020);
    case 1:
        if (actor->lighting.frame == 16)
            playActorSound(67, actor);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->flags &= ~ActorInEvent;
        playActorAnimation(actor, 124, 0);
        castBs00Spell(actor, ThunderStrike, actor->lighting.rotation.y);
        createMagicSpark(&actor->lighting);
        createThunderRing(actor);
        playActorSound(0xd69, actor);
        playActorSound(75, actor);
        ++actor->phase;
    case 2:
        FINISH_SPELL();
    }
}
