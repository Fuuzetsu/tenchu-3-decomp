#include "bs00_actions.h"
#include "bs16_actions.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent bs00Walk[] = {
    {5, FrameEffect, 1, 2}, {5, FrameFootstep, 2, 0}, {47, FrameEffect, 1, 3},
    {47, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs00Run[] = {
    {2, FrameEffect, 1, 2}, {2, FrameFootstep, 4, 0}, {22, FrameEffect, 1, 3},
    {22, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs00Forward[] = {
    {12, FrameEffect, 1, 2}, {12, FrameFootstep, 2, 0}, {14, FrameFootstep, 9, 0},
    {16, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs00Back[] = {
    {28, FrameEffect, 1, 2}, {28, FrameFootstep, 2, 0}, {30, FrameFootstep, 9, 0},
    {32, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs00StrafePositive[] = {
    {32, FrameEffect, 1, 2}, {32, FrameFootstep, 2, 0}, {35, FrameEffect, 1, 3},
    {35, FrameFootstep, 9, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs00StrafeNegative[] = {
    {28, FrameEffect, 1, 2}, {28, FrameFootstep, 2, 0}, {30, FrameFootstep, 9, 0},
    {32, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs00ExtraStride[] = {
    {2, FrameEffect, 1, 3}, {2, FrameFootstep, 4, 0}, {22, FrameEffect, 1, 2},
    {22, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs00GrabSounds[] = {
    {5, FrameSound, 0xd66, 0}, {65, FrameSound, 0xd5b, 0}, {65, FrameSound, 67, 0},
    {65, FrameSound, 0x3ec, 0}, {132, FrameSound, 0xd6c, 0}, {160, FrameSound, 33, 0},
    {226, FrameShake, 1, 0}, {226, FrameSound, 32, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs00WeaponStrike[] = {
    {21, FrameVisibility, 1, 1}, {23, FrameRandomSound, 1, 0}, {23, FrameVoice, 15, 0},
    {24, FrameDamage, 10, 10}, {24, FrameBeginAttack, 0xb0000, 0x10000},
    {28, FrameEndAttack, 0, 0}, {28, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs00Voice[] = {
    {60, FrameVoice, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs16GuardHit[] = {
    {17, FrameRandomSound, 1, 0}, {17, FrameVoice, 15, 0}, {17, FrameDamage, 40, 60},
    {17, FrameBeginAttack, 0xb0090, 0x70000}, {23, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs16OpeningHit[] = {
    {1, FrameBeginGuard, 0, 0}, {26, FrameRandomSound, 1, 0}, {26, FrameVoice, 15, 0},
    {26, FrameDamage, 10, 30}, {26, FrameBeginAttack, 0xb0000, 0x20000},
    {31, FrameEndAttack, 0, 0}, {38, FrameEndGuard, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs16SlidingHit[] = {
    {1, FrameBeginGuard, 0, 0}, {21, FrameRandomSound, 1, 0}, {21, FrameVoice, 15, 0},
    {21, FrameDamage, 10, 30}, {21, FrameBeginAttack, 0xb0000, 0xa0000},
    {26, FrameEndAttack, 0, 0}, {27, FrameEndGuard, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs16LastHit[] = {
    {1, FrameBeginGuard, 0, 0}, {25, FrameRandomSound, 1, 0}, {25, FrameVoice, 15, 0},
    {25, FrameDamage, 15, 30}, {25, FrameBeginAttack, 0xb0002, 0x20000},
    {29, FrameEndAttack, 0, 0}, {32, FrameEndGuard, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs16GrabSounds[] = {
    {12, FrameSound, 0xd78, 0}, {20, FrameSound, 67, 0}, {20, FrameSound, 0x3e9, 0},
    {50, FrameSound, 65, 0}, {80, FrameSound, 0xd77, 0}, {82, FrameSound, 63, 0},
    {82, FrameSound, 0x3eb, 0}, {112, FrameSound, 63, 0}, {114, FrameSound, 0xd79, 0},
    {115, FrameSound, 0x3ed, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs16QuakeSounds[] = {
    {2, FrameSound, 0xd7b, 0}, {28, FrameSound, 33, 0}, {47, FrameSound, 0xd86, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs17OpeningHit[] = {
    {1, FrameBeginGuard, 0, 0}, {15, FrameSound, 63, 0}, {15, FrameVoice, 15, 0},
    {15, FrameDamage, 10, 10}, {15, FrameBeginAttack, 0xc0000, 0xa0000},
    {20, FrameEndAttack, 0, 0}, {34, FrameSound, 63, 0}, {34, FrameVoice, 15, 0},
    {34, FrameDamage, 10, 10}, {34, FrameBeginAttack, 0xc0000, 0x20000},
    {39, FrameEndAttack, 0, 0}, {42, FrameEndGuard, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs17SecondHit[] = {
    {10, FrameSound, 63, 0}, {10, FrameVoice, 15, 0}, {10, FrameDamage, 10, 10},
    {10, FrameBeginAttack, 0xc0000, 0x20000}, {26, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs17LastHit[] = {
    {24, FrameSound, 63, 0}, {24, FrameVoice, 15, 0}, {24, FrameDamage, 10, 10},
    {24, FrameBeginAttack, 0xc0002, 0x80000}, {29, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs17RushEvents[] = {
    {1, FrameSound, 63, 0}, {1, FrameVoice, 15, 0}, {1, FrameDamage, 10, 10},
    {1, FrameBeginAttack, 512, 0x70000}, {23, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs17GrabStart[] = {
    {4, FrameSound, 0xd78, 0}, {17, FrameSound, 67, 0}, {17, FrameSound, 0x3e9, 0},
    {52, FrameSound, 0xd77, 0}, {62, FrameSound, 0xc7e, 0}, {62, FrameSound, 0x3e9, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

// The release clip enters the same list at its fourth event.
DATA_SECTION ActorFrameEvent bs17GrabHold[] = {
    {22, FrameSound, 0xd77, 0}, {34, FrameSound, 0xc7e, 0}, {34, FrameSound, 0x3e9, 0},
    {29, FrameUnpair, 0, 0}, {40, FrameSound, 8, 0}, {43, FrameSound, 0xd7d, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs17RushStart[] = {
    {1, FrameSound, 67, 0}, {2, FrameSound, 0xd7d, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs17CaptureEvents[] = {
    {6, FrameSound, 67, 0},
    {6, FrameSound, 0x3eb, 0},
    {99, FrameSound, 0xd87, 0},
    {99, FrameSound, 0x3e9, 0},
    {99, FrameParamCallback, (unsigned)(unsigned long)damageShotSubject, 10},
    {131, FrameSound, 0xd87, 0},
    {131, FrameSound, 0x3ea, 0},
    {131, FrameParamCallback, (unsigned)(unsigned long)damageShotSubject, 10},
    {152, FrameSound, 0xd87, 0},
    {152, FrameSound, 0x3e9, 0},
    {152, FrameParamCallback, (unsigned)(unsigned long)damageShotSubject, 10},
    {178, FrameSound, 0xd87, 0},
    {178, FrameSound, 0x3ea, 0},
    {178, FrameParamCallback, (unsigned)(unsigned long)damageShotSubject, 10},
    {230, FrameUnpair, 0, 0},
    {244, FrameSound, 8, 0},
    {260, FrameSound, 0xd7a, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent *bs00Events[] = {
    bs00Walk, bs00Run, bs00Forward,
    bs00Back, bs00StrafePositive, bs00StrafeNegative,
    bs00Walk, bs00WeaponStrike, bs00GrabSounds,
    bs00GrabSounds, bs00GrabSounds, bs00GrabSounds,
    bs00GrabSounds, bs00GrabSounds, bs00GrabSounds,
    bs00GrabSounds, bs00Voice, bs00ExtraStride
};

DATA_SECTION ActorFrameEvent *bs16Events[] = {
    bs00Walk, bs00Run, bs00Forward,
    bs00Back, bs00StrafePositive, bs00StrafeNegative,
    bs00Walk, bs16GuardHit, bs16OpeningHit,
    bs16SlidingHit, bs16LastHit, bs16GrabSounds,
    bs16QuakeSounds, bs00GrabSounds, bs00GrabSounds,
    bs00GrabSounds, bs00Voice, bs00ExtraStride
};

DATA_SECTION ActorFrameEvent *bs17Events[] = {
    bs00Walk, bs00Run, bs00Forward,
    bs00Back, bs00StrafePositive, bs00StrafeNegative,
    bs00Walk, bs00WeaponStrike, bs17OpeningHit,
    bs17SecondHit, bs17LastHit, bs17RushEvents,
    bs17GrabStart, bs17GrabHold, bs17GrabHold + 3,
    bs17RushStart, bs17CaptureEvents, bs00ExtraStride
};
