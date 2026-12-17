#include "combat_decisions.h"

#define EM00_TYPE47
#define AIM_RANGE 1500.0f
#define PROFILE em00Type47Tactics
unsigned fightEm00Type47(Actor *actor)
#include "guard_ranged.inl"
#undef EM00_TYPE47

#define AIM_RANGE 500.0f
#define PROFILE em00Type50Tactics
unsigned fightEm00Type50(Actor *actor)
#include "guard_ranged.inl"

#define AIM_RANGE 500.0f
#define PROFILE em00Type109Tactics
unsigned fightEm00Type109(Actor *actor)
#include "guard_ranged.inl"

#define EM05_TYPE58
#define PROFILE em05Type58Tactics
unsigned fightEm05Type58(Actor *actor)
#include "guard_ranged.inl"
#undef EM05_TYPE58

#define EM18_TYPE74
#define PROFILE em18Type74Tactics
unsigned fightEm18Type74(Actor *actor)
#include "guard_ranged.inl"
#undef EM18_TYPE74
