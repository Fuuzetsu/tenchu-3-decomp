#include "enemy_behavior.h"
#include "knockdown.h"

// Queue X at the midpoint of the first and second swings. The second
// choice waits for confirmation that the combo actually advanced.
#define MIDPOINT_COMBO(name, second, midpoint)                         \
    void name(Actor *actor)                                           \
    {                                                                 \
        AttackSequence *attack = &actor->attack;                      \
        approachEnemyHeading(actor, 1.5707964f);                      \
        switch (actor->behaviorPhase) {                               \
        case 0:                                                       \
            actor->behaviorPhase = randomBelow(3) ? 1 : 2;            \
            break;                                                    \
        case 1:                                                       \
            if (actor->lighting.motionFrame >= midpoint) {            \
                actor->buttons = ButtonX;                             \
                actor->behaviorPhase = 2;                             \
            }                                                         \
            break;                                                    \
        case 2:                                                       \
            if (actor->animation == second)                           \
                actor->behaviorPhase = 3;                             \
            break;                                                    \
        case 3:                                                       \
            actor->behaviorPhase = randomBelow(2) == 1 ? 5 : 4;       \
            break;                                                    \
        case 4:                                                       \
            if (actor->lighting.motionFrame >= midpoint) {            \
                actor->buttons = ButtonX;                             \
                actor->behaviorPhase = 5;                             \
            }                                                         \
        }                                                             \
    }

MIDPOINT_COMBO(readBs08Swings, 117, actor->lighting.lastFrame / 2)
MIDPOINT_COMBO(readBs10Swings, 117, actor->lighting.lastFrame * 0.5f)
MIDPOINT_COMBO(readEm08Swings, 118, actor->lighting.lastFrame / 2)

void clearBs11Input(Actor *actor)
{
    if (!enemyMode)
        actor->buttons = 0;
}
