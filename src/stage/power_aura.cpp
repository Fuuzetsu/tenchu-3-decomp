#include "sinm.h"
#include "game_state.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION int powerJoints[6] = {14, 15, 18, 19, 10, 8};

#define CREATE_AURA createRedAura
#define UPDATE_AURA updateRedAura
#define DRAW_AURA drawRedAura
#define RENDER_AURA renderRedAura
#define AURA_NAME "efRIKI"
#include "power_aura.inl"

#define GOLD_AURA
#define CREATE_AURA createGoldAura
#define UPDATE_AURA updateGoldAura
#define DRAW_AURA drawGoldAura
#define RENDER_AURA renderGoldAura
#define AURA_NAME "efCHOU"
#include "power_aura.inl"
#undef GOLD_AURA

#define EXTERNAL_TIMER
#define CREATE_AURA createTimedAura
#define UPDATE_AURA updateTimedAura
#define DRAW_AURA drawTimedAura
#define RENDER_AURA renderRedAura
#define AURA_NAME "TAura"
#include "power_aura.inl"
#undef EXTERNAL_TIMER
