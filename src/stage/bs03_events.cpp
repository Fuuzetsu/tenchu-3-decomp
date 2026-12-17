#include "bs03_actions.h"
#include "bs10_actions.h"
#include "bs16_actions.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent bs03Walk[] = {
    {43, FrameEffect, 1, 2}, {43, FrameSound, 0xd5e, 0}, {43, FrameShake, 0, 0},
    {77, FrameEffect, 1, 3}, {77, FrameSound, 0xd5e, 0}, {77, FrameShake, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs03Back[] = {
    {30, FrameEffect, 1, 3}, {30, FrameSound, 0xd5e, 0}, {30, FrameShake, 0, 0},
    {57, FrameEffect, 1, 2}, {57, FrameSound, 0xd5e, 0}, {57, FrameShake, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs03StrafePositive[] = {
    {28, FrameEffect, 1, 3}, {28, FrameSound, 0xd5e, 0}, {28, FrameShake, 0, 0},
    {55, FrameEffect, 1, 2}, {55, FrameSound, 0xd5e, 0}, {55, FrameShake, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs03StrafeNegative[] = {
    {26, FrameEffect, 1, 2}, {26, FrameSound, 0xd5e, 0}, {26, FrameShake, 0, 0},
    {55, FrameEffect, 1, 3}, {55, FrameSound, 0xd5e, 0}, {55, FrameShake, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs03Run[] = {
    {7, FrameEffect, 1, 2}, {7, FrameSound, 0xd5e, 0}, {7, FrameShake, 0, 0},
    {23, FrameEffect, 1, 3}, {23, FrameSound, 0xd5e, 0}, {23, FrameShake, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs03SpecialEvents[] = {
    {1, FrameBeginGuard, 0, 0}, {24, FrameVisibility, 1, 1}, {24, FrameRandomSound, 4, 0},
    {24, FrameVoice, 15, 0}, {24, FrameDamage, 20, 100},
    {24, FrameBeginAttack, 0x800045, 0x10000}, {31, FrameEndGuard, 0, 0},
    {31, FrameEndAttack, 0, 0}, {31, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs03StrikeEvents[] = {
    {1, FrameBeginGuard, 0, 0}, {22, FrameVisibility, 1, 1}, {22, FrameRandomSound, 4, 0},
    {22, FrameVoice, 15, 0}, {22, FrameDamage, 13, 100},
    {22, FrameBeginAttack, 0x800041, 0x10000}, {28, FrameEndGuard, 0, 0},
    {30, FrameEndAttack, 0, 0}, {30, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs03Attack59Events[] = {
    {1, FrameBeginGuard, 0, 0}, {22, FrameVisibility, 1, 1}, {22, FrameRandomSound, 4, 0},
    {22, FrameVoice, 16, 0}, {24, FrameDamage, 30, 100},
    {24, FrameBeginAttack, 0x20050, 0x10000}, {30, FrameEndGuard, 0, 0},
    {50, FrameEndAttack, 0, 0}, {60, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs03Attack57Events[] = {
    {1, FrameBeginGuard, 0, 0}, {10, FrameVisibility, 1, 1}, {10, FrameRandomSound, 4, 0},
    {10, FrameVoice, 16, 0}, {10, FrameDamage, 12, 12},
    {10, FrameBeginAttack, 0x800043, 0x10000}, {38, FrameEndGuard, 0, 0},
    {50, FrameVoice, 16, 0}, {50, FrameRandomSound, 4, 0}, {50, FrameDamage, 12, 12},
    {50, FrameBeginAttack, 0x800043, 0x10000}, {84, FrameVoice, 16, 0},
    {84, FrameRandomSound, 4, 0}, {84, FrameDamage, 20, 20},
    {84, FrameBeginAttack, 0x800043, 0x10000}, {92, FrameEndAttack, 0, 0},
    {92, FrameVisibility, 1, 0}, {133, FrameShake, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs03Attack58Events[] = {
    {1, FrameBeginGuard, 0, 0}, {1, FrameEnterEvent, 0, 0}, {21, FrameSound, 63, 0},
    {21, FrameSound, 0xce7, 0}, {21, FrameDamage, 5, 5}, {21, FrameBeginAttack, 640, 0xa0000},
    {22, FrameEndGuard, 0, 0}, {27, FrameEndAttack, 0, 0}, {27, FrameLeaveEvent, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs03CaptureEvents[] = {
    {1, FrameSound, 67, 0}, {14, FrameSound, 33, 0}, {14, FrameSound, 0xce5, 0},
    {18, FrameSound, 6, 0}, {72, FrameShake, 1, 0}, {72, FrameSubjectVibrate, 5, 20},
    {72, FrameSound, 0xc7e, 0}, {74, FrameSound, 0x3ec, 0},
    {74, FrameParamCallback, (unsigned)(unsigned long)damageShotSubject, 5},
    {132, FrameSound, 33, 0}, {132, FrameSound, 0xce6, 0},
    {134, FrameSound, 6, 0}, {189, FrameSound, 0xc7e, 0}, {189, FrameSound, 0x3eb, 0},
    {189, FrameShake, 1, 0}, {189, FrameSubjectVibrate, 5, 20},
    {189, FrameParamCallback, (unsigned)(unsigned long)damageShotSubject, 5},
    {252, FrameSound, 0xce7, 0},
    {252, FrameSound, 33, 0}, {257, FrameSound, 6, 0}, {306, FrameSound, 0xcea, 0},
    {306, FrameSound, 24, 0}, {329, FrameSound, 67, 0}, {359, FrameShake, 2, 0},
    {359, FrameSubjectVibrate, 5, 45}, {359, FrameSound, 28, 0}, {359, FrameSound, 0xc7e, 0},
    {359, FrameSound, 0x3ed, 0},
    {359, FrameParamCallback, (unsigned)(unsigned long)damageShotSubject, 20},
    {360, FrameNegative, 1, 20}, {363, FrameShake, 2, 0},
    {425, FrameParamCallback, (unsigned)(unsigned long)damageShotSubject, 10},
    {425, FrameSound, 65, 0}, {438, FrameShake, 0, 0},
    {438, FrameSubjectVibrate, 5, 25}, {438, FrameSound, 68, 0}, {438, FrameSound, 32, 0},
    {487, FrameSound, 8, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs03Voice[] = {
    {62, FrameSound, 68, 0}, {70, FrameVoice, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent *bs03Events[] = {
    bs03Walk, bs03Run, bs03Walk,
    bs03Back, bs03StrafePositive, bs03StrafeNegative,
    bs03Walk, bs10SlideEvents, bs03SpecialEvents,
    bs03StrikeEvents, bs03Attack59Events, bs03Attack57Events,
    bs03SpecialEvents, bs03SpecialEvents, bs03SpecialEvents,
    bs03SpecialEvents, bs03Voice, 0
};
