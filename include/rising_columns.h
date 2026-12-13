#pragma once

#include "game_math.h"

template<int N> struct RisingColumns {
    Vec4 position[N], base[N], velocity[N];
    short tile[N];
    float size[N];
    unsigned char alpha[N];
    short timer[N], phase[N];
};
