#include "game_math.h"

extern "C" int rand();

float randomUnit()
{
    return rand() * (1.0f / 32768.0f);
}

int randomInt()
{
    return rand();
}

int randomBelow(int limit)
{
    // The integer multiplication precedes conversion to float.
    return (int)((rand() * limit) * (1.0f / 32768.0f));
}
