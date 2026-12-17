#include "bs02_actions.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent bs02Footsteps[] = {
    {1, FrameEffect, 1, 2}, {1, FrameFootstep, 4, 0}, {14, FrameEffect, 1, 3},
    {14, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs02Forward[] = {
    {0, FrameEnterEvent, 0, 0}, {5, FrameLeaveEvent, 0, 0}, {8, FrameVoice, 15, 0},
    {8, FrameModelEffect, 1, 0}, {10, FrameSound, 63, 0}, {11, FrameDamage, 8, 8},
    {11, FrameBeginAttack, 0x210001, 0xc0000}, {17, FrameEndAttack, 0, 0},
    {17, FrameModelEffect, 0, 0}, {48, FrameEffect, 1, 3}, {48, FrameFootstep, 4, 0},
    {50, FrameEffect, 1, 2}, {50, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs02Opening[] = {
    {0, FrameEnterEvent, 0, 0}, {4, FrameVoice, 15, 0}, {5, FrameLeaveEvent, 0, 0},
    {6, FrameEffect, 1, 2}, {8, FrameFootstep, 4, 0}, {8, FrameSound, 63, 0},
    {9, FrameModelEffect, 1, 0}, {9, FrameDamage, 8, 8},
    {9, FrameBeginAttack, 0xa10000, 0xc0000}, {11, FrameModelEffect, 0, 0},
    {13, FrameEndAttack, 0, 0}, {27, FrameEffect, 1, 3}, {27, FrameFootstep, 4, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs02SpecialEvents[] = {
    {16, FrameVoice, 16, 0}, {16, FrameModelEffect, 1, 0}, {24, FrameSound, 63, 0},
    {24, FrameDamage, 18, 18}, {25, FrameBeginAttack, 0xa10041, 0xc0000},
    {32, FrameEndAttack, 0, 0}, {32, FrameModelEffect, 0, 0}, {35, FrameEffect, 1, 2},
    {35, FrameFootstep, 4, 0}, {42, FrameEffect, 1, 3}, {42, FrameFootstep, 4, 0},
    {68, FrameEffect, 1, 2}, {68, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs02Slide[] = {
    {9, FrameVoice, 16, 0}, {9, FrameSound, 63, 0}, {12, FrameDamage, 12, 12},
    {12, FrameBeginAttack, 0x210001, 0xc0000}, {12, FrameModelEffect, 1, 0},
    {20, FrameEndAttack, 0, 0}, {20, FrameModelEffect, 0, 0}, {34, FrameEffect, 1, 3},
    {34, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs02Weapon[] = {
    {0, FrameEnterEvent, 0, 0}, {5, FrameVoice, 21, 0}, {15, FrameDamage, 28, 28},
    {15, FrameBeginAttack, 0xa10002, 0xc0000}, {17, FrameModelEffect, 1, 0},
    {17, FrameSound, 63, 0}, {21, FrameLeaveEvent, 0, 0}, {24, FrameDamage, 28, 28},
    {24, FrameBeginAttack, 0xa10002, 0xc0000}, {26, FrameModelEffect, 1, 1},
    {29, FrameSound, 63, 0}, {32, FrameModelEffect, 0, 0}, {33, FrameDamage, 28, 28},
    {33, FrameBeginAttack, 0xa10002, 0x40000}, {50, FrameEndAttack, 0, 0},
    {52, FrameEffect, 2, 17}, {53, FrameFootstep, 8, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs02Finish[] = {
    {9, FrameVoice, 16, 0}, {9, FrameModelEffect, 1, 0}, {11, FrameSound, 63, 0},
    {11, FrameDamage, 6, 20}, {11, FrameBeginAttack, 0xa10002, 0xc0000},
    {17, FrameModelEffect, 0, 0}, {17, FrameSound, 63, 0}, {17, FrameDamage, 15, 30},
    {17, FrameBeginAttack, 0xa10002, 0x40000}, {18, FrameModelEffect, 0, 1},
    {32, FrameModelEffect, 0, 0}, {34, FrameEndAttack, 0, 0}, {39, FrameEffect, 1, 3},
    {39, FrameFootstep, 4, 0}, {45, FrameEffect, 1, 2}, {45, FrameFootstep, 4, 0},
    {94, FrameFootstep, 4, 0}, {95, FrameEffect, 1, 3}, {96, FrameEffect, 1, 2},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs02HeavyStrike[] = {
    {0, FrameEnterEvent, 0, 0}, {13, FrameVoice, 22, 0}, {13, FrameSound, 24, 0},
    {16, FrameLeaveEvent, 0, 0}, {26, FrameDamage, 5, 5}, {26, FrameBeginAttack, 640, 0x70000},
    {27, FrameModelEffect, 0, 1}, {30, FrameSound, 63, 0}, {37, FrameModelEffect, 0, 0},
    {53, FrameSound, 63, 0}, {53, FrameDamage, 50, 50},
    {53, FrameBeginAttack, 0x210002, 0x40000}, {62, FrameModelEffect, 0, 1},
    {70, FrameModelEffect, 0, 0}, {76, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs02ThrowEvents[] = {
    {78, FrameSound, 63, 0}, {88, FrameSound, 49, 0}, {88, FrameShake, 1, 0},
    {88, FrameSubjectVibrate, 100, 5}, {88, FrameCutEffect, 20, 0}, {88, FrameSound, 1, 0},
    {148, FrameSound, 49, 0}, {152, FrameCutEffect, 20, 0}, {152, FrameSound, 2, 0},
    {165, FrameVoice, 23, 0}, {273, FrameCutEffect, 20, 0}, {273, FrameSound, 2, 0},
    {302, FrameCutEffect, 20, 0}, {302, FrameSound, 2, 0}, {347, FrameCutEffect, 20, 0x40000},
    {347, FrameSound, 2, 0}, {352, FrameCutEffect, 20, 0x20000}, {352, FrameSound, 2, 0},
    {357, FrameCutEffect, 20, 0x30000}, {357, FrameSound, 2, 0},
    {362, FrameCutEffect, 20, 0x50000}, {362, FrameSound, 2, 0},
    {367, FrameCutEffect, 20, 0x10000}, {367, FrameSound, 2, 0}, {400, FrameVoice, 24, 0},
    {400, FrameShake, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs02Impact[] = {
    {2, FrameEffect, 4, 1}, {2, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent *bs02Events[] = {
    bs02Footsteps, bs02Footsteps, bs02Footsteps,
    bs02Footsteps, bs02Footsteps, bs02Footsteps,
    bs02Footsteps, bs02Weapon, bs02Forward,
    bs02Opening, bs02SpecialEvents, bs02Slide,
    bs02Weapon, bs02Finish, bs02HeavyStrike,
    bs02ThrowEvents, bs02Forward, bs02Footsteps
};
