#include "combat_decisions.h"

#define EM00_SENTRY
#define AIM_RANGE 1500.0f
#define PURSUIT_RANGE 400.0f
#define NEAR_RANGE 350.0f
#define FAR_RANGE 450.0f
#define PROFILE em00SentryTactics
unsigned fightEm00Sentry(Actor *actor)
#include "guard_sentry.inl"
#undef EM00_SENTRY

#define EM00_VARIANT
#define AIM_RANGE 1500.0f
#define PURSUIT_RANGE 400.0f
#define NEAR_RANGE 350.0f
#define FAR_RANGE 550.0f
#define PROFILE em00VariantTactics
unsigned fightEm00Variant(Actor *actor)
#include "guard_sentry.inl"
#undef EM00_VARIANT

#define CLOSE_BACKSTEP
#define REPEAT_WHILE_BUSY
#define SELECT_WHILE_TURNING
#define AIM_RANGE 500.0f
#define PURSUIT_RANGE 400.0f
#define NEAR_RANGE 350.0f
#define FAR_RANGE 450.0f
#define PROFILE em00Type49Tactics
unsigned fightEm00Type49(Actor *actor)
#include "guard_sentry.inl"
#undef SELECT_WHILE_TURNING
#undef REPEAT_WHILE_BUSY
#undef CLOSE_BACKSTEP

#define EM05_TYPE57
#define AIM_RANGE 1500.0f
#define PURSUIT_RANGE 400.0f
#define NEAR_RANGE 350.0f
#define FAR_RANGE 450.0f
#define PROFILE em05Type57Tactics
unsigned fightEm05Type57(Actor *actor)
#include "guard_sentry.inl"
#undef EM05_TYPE57

#define EM00_TYPE48
#define PURSUIT_RANGE 400.0f
#define PROFILE em00Type48Tactics
unsigned fightEm00Type48(Actor *actor)
#include "guard_combo.inl"
#undef EM00_TYPE48

#define PURSUIT_RANGE 400.0f
#define PROFILE em00Type51Tactics
unsigned fightEm00Type51(Actor *actor)
#include "guard_combo.inl"

#define PURSUIT_RANGE 330.0f
#define PROFILE em00Type110Tactics
unsigned fightEm00Type110(Actor *actor)
#include "guard_combo.inl"
