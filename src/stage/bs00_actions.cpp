#include "actor_events.h"
#include "actor_movement.h"
#include "bs00_actions.h"
#include "enemy.h"
#include "linkage.h"
#include "magic_spark.h"
#include "screen.h"

DATA_SECTION Vec4 bs00WarpPoints[3][8] = {
    {
        {1500, -1000, -2080, 1}, {1033, -1000, -1818, 1},
        {920, -1016, -1331, 1}, {1199, -1030, -818, 1},
        {1768, -1030, -818, 1}, {2077, -1022, -1276, 1},
        {2068, -1000, -1873, 1}, {1500, -1030, -818, 1}
    }
};

#define WARP_POINTS bs00WarpPoints
#include "fixed_warp.inl"
#undef WARP_POINTS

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
