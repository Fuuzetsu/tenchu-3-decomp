#include "waterfall.h"

unsigned stage4EffectMask(const Vec4 *position)
{
    if (position->x > 6000)
        return 0x1000;
    return 2;
}

int effectMaskActive(unsigned mask)
{
    if (activeAreaMask & mask)
        return 1;
    return 0;
}
