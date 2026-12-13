#include "sinm.h"
#include "cut_quad.h"
#include "view.h"

#define AURA_RGB 0x780f00
#define AURA_ALPHA(value) (unsigned(value) * 2)
void renderRedAura(PowerAura *aura, int screen)
#include "power_aura_draw.inl"

#define AURA_RGB 0xffff00
#define AURA_ALPHA(value) unsigned(value)
void renderGoldAura(PowerAura *aura, int screen)
#include "power_aura_draw.inl"
