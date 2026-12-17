#include "bs04_actions.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent bs04Walk[] = {
    {43, FrameEffect, 1, 2}, {43, FrameSound, 0xc87, 0}, {85, FrameEffect, 1, 3},
    {85, FrameSound, 0xc87, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs04Run[] = {
    {6, FrameEffect, 1, 2}, {6, FrameSound, 0xc87, 0}, {40, FrameEffect, 1, 3},
    {40, FrameSound, 0xc87, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs04Back[] = {
    {1, FrameEffect, 1, 3}, {1, FrameSound, 0xc87, 0}, {31, FrameEffect, 1, 2},
    {31, FrameSound, 0xc87, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs04StrafePositive[] = {
    {19, FrameEffect, 1, 3}, {19, FrameSound, 0xc87, 0}, {19, FrameEffect, 1, 2},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs04StrafeNegative[] = {
    {19, FrameEffect, 1, 2}, {19, FrameSound, 0xc87, 0}, {19, FrameEffect, 1, 3},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs04StrikeEvents[] = {
    {16, FrameSound, 63, 0}, {16, FrameVoice, 15, 0}, {16, FrameDamage, 10, 100},
    {16, FrameBeginAttack, 0x200004, 0x80000}, {21, FrameEndAttack, 0, 0},
    {45, FrameSound, 63, 0}, {45, FrameVoice, 15, 0}, {45, FrameDamage, 10, 100},
    {45, FrameBeginAttack, 0x200012, 0x80000}, {49, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs04Weapon[] = {
    {22, FrameVisibility, 1, 1}, {22, FrameRandomSound, 1, 0}, {22, FrameVoice, 15, 0},
    {25, FrameDamage, 20, 100}, {25, FrameBeginAttack, 16, 0x10000}, {38, FrameEndAttack, 0, 0},
    {38, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs04ThrowSounds[] = {
    {8, FrameSound, 67, 0}, {8, FrameSound, 0xcaf, 0}, {52, FrameSound, 63, 0},
    {62, FrameSound, 71, 0}, {103, FrameSound, 63, 0}, {110, FrameSound, 67, 0},
    {115, FrameSound, 0xcb0, 0}, {160, FrameSound, 63, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs04WhirlEnd[] = {
    {10, FrameSound, 62, 0}, {25, FrameSound, 62, 0}, {45, FrameSound, 62, 0},
    {70, FrameSound, 62, 0}, {100, FrameSound, 62, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs04VolleyEvents[] = {
    {13, FrameSound, 0xc83, 0}, {31, FrameSound, 0xc83, 0}, {47, FrameSound, 0xc83, 0},
    {62, FrameSound, 0xc83, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs04ExtraStride[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent *bs04Events[] = {
    bs04Walk, bs04Run, bs04Walk,
    bs04Back, bs04StrafePositive, bs04StrafeNegative,
    bs04Walk, bs04Weapon, bs04StrikeEvents,
    bs04ThrowSounds, bs04WhirlEnd, bs04VolleyEvents,
    bs04StrikeEvents, bs04StrikeEvents, bs04StrikeEvents,
    bs04StrikeEvents, bs04StrikeEvents, bs04ExtraStride
};
