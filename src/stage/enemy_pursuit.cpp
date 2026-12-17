#include "enemy_behavior.h"
#include "screen.h"

#define SIDESTEP()                                                                       \
    actor->behaviorInput = randomInt() & 1 ? BlackButton | Left : BlackButton | Right;   \
    actor->behaviorPhase = 30;                                                           \
    actor->behaviorTimer = gameFlags & Timing50Hz ? 100 : 120;                           \
    return actor->behaviorInput

#include "enemy_pursuit.inl"
#define BOSS_PURSUIT
#include "enemy_pursuit.inl"
#undef BOSS_PURSUIT
#undef SIDESTEP
