#include "enemy_aura.h"

void createPurpleAura(ModelLighting *model, float *health)
{
    createAura(model, health, 0x301e2d);
    createAuraBreath(model, health, 0x301e2d);
}

void createGreenAura(ModelLighting *model, float *health)
{
    createAura(model, health, 0x30500a);
    createAuraBreath(model, health, 0x30500a);
}

void createBlueAura(ModelLighting *model, float *health)
{
    createAura(model, health, 0x28283c);
    createAuraBreath(model, health, 0x28283c);
}
