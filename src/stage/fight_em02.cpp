#include "combat_decisions.h"

#define PROFILE em02Type52Tactics
unsigned fightEm02Type52(Actor *actor)
#include "guard_melee.inl"

#define PROFILE em02Variant52Tactics
unsigned fightEm02Variant52(Actor *actor)
#include "guard_melee.inl"

#define SHORT_RANGE
#define PROFILE em02Type53Tactics
unsigned fightEm02Type53(Actor *actor)
#include "guard_melee.inl"

#define PROFILE em02Variant53Tactics
unsigned fightEm02Variant53(Actor *actor)
#include "guard_melee.inl"
#undef SHORT_RANGE

#define EM03
#define PROFILE em03Tactics
unsigned fightEm03(Actor *actor)
#include "guard_melee.inl"

#define PROFILE em03VariantTactics
unsigned fightEm03Variant(Actor *actor)
#include "guard_melee.inl"
#undef EM03

#define EM04_TYPE55
#define PROFILE em04Type55Tactics
unsigned fightEm04Type55(Actor *actor)
#include "guard_melee.inl"

#define PROFILE em04Variant55Tactics
unsigned fightEm04Variant55(Actor *actor)
#include "guard_melee.inl"
#undef EM04_TYPE55

#define SHORT_RANGE
#define EM04_TYPE56
#define PROFILE em04Type56Tactics
unsigned fightEm04Type56(Actor *actor)
#include "guard_melee.inl"
#undef EM04_TYPE56

#define PROFILE em04Variant56Tactics
unsigned fightEm04Variant56(Actor *actor)
#include "guard_melee.inl"
#undef SHORT_RANGE
