#include "combat_decisions.h"

#define EM11_TYPE65
#define PURSUIT_RANGE 330.0f
#define PROFILE em11Type65Tactics
unsigned fightEm11Type65(Actor *actor)
#include "guard_combo.inl"
#undef EM11_TYPE65

#define EM18_TYPE75
#define PURSUIT_RANGE 400.0f
#define PROFILE em18Type75Tactics
unsigned fightEm18Type75(Actor *actor)
#include "guard_combo.inl"
#undef EM18_TYPE75

#define EM28
#define PROFILE em28Tactics
unsigned fightEm28(Actor *actor)
#include "guard_melee.inl"

#define PROFILE em28VariantTactics
unsigned fightEm28Variant(Actor *actor)
#include "guard_melee.inl"
#undef EM28

#define CLOSE_BACKSTEP
#define REPEAT_WHILE_BUSY
#define SELECT_WHILE_TURNING
#define AIM_RANGE 500.0f
#define PURSUIT_RANGE 400.0f
#define NEAR_RANGE 250.0f
#define FAR_RANGE 550.0f
#define PROFILE em18Type73Tactics
unsigned fightEm18Type73(Actor *actor)
#include "guard_sentry.inl"
#undef SELECT_WHILE_TURNING
#undef REPEAT_WHILE_BUSY

#define AIM_RANGE 1500.0f
#define PURSUIT_RANGE 180.0f
#define NEAR_RANGE 300.0f
#define FAR_RANGE 450.0f
#define PROFILE em24Tactics
unsigned fightEm24(Actor *actor)
#include "guard_sentry.inl"

#define REPEAT_WHILE_BUSY
#define AIM_RANGE 500.0f
#define PURSUIT_RANGE 180.0f
#define NEAR_RANGE 300.0f
#define FAR_RANGE 400.0f
#define FIRST_CUTOFF 50
#define SECOND_CUTOFF 70
#define PROFILE em29Tactics
unsigned fightEm29(Actor *actor)
#include "guard_sentry.inl"

#define AIM_RANGE 500.0f
#define PURSUIT_RANGE 250.0f
#define NEAR_RANGE 320.0f
#define FAR_RANGE 550.0f
#define FIRST_CUTOFF 20
#define SECOND_CUTOFF 50
#define PROFILE em30Tactics
unsigned fightEm30(Actor *actor)
#include "guard_sentry.inl"
#undef REPEAT_WHILE_BUSY
#undef CLOSE_BACKSTEP
