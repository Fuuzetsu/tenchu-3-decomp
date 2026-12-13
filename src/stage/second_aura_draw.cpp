#include "enemy_aura.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "screen_capture.h"

void drawAuraHeat(SecondAura *emitter, AuraHeat *effect, int joint)
{
    renderAuraHeat(emitter, effect, joint);
}

#define AURA_HEAT
void renderAuraHeat(SecondAura *emitter, AuraHeat *effect, int joint)
#include "capture_diamond.inl"
#undef AURA_HEAT

void drawAuraSmoke(void *task)
{
    AuraSmoke *smoke = (AuraSmoke *)task;
    renderAuraSmoke(smoke);
}

void renderAuraSmoke(AuraSmoke *smoke)
#include "aura_smoke_draw.inl"

#define ROTATING_BREATH
void renderAuraBreath(AuraBreath *smoke)
#include "aura_smoke_draw.inl"
#undef ROTATING_BREATH
