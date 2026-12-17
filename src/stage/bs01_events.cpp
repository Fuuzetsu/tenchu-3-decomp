#include "bs01_actions.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent bs01Walk[] = {
    {43, FrameEffect, 1, 2}, {43, FrameFootstep, 2, 0}, {85, FrameEffect, 1, 3},
    {85, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs01Run[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs01Back[] = {
    {30, FrameEffect, 1, 3}, {30, FrameFootstep, 2, 0}, {57, FrameEffect, 1, 2},
    {57, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs01StrafePositive[] = {
    {28, FrameEffect, 1, 3}, {28, FrameFootstep, 2, 0}, {55, FrameEffect, 1, 2},
    {55, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs01StrafeNegative[] = {
    {26, FrameEffect, 1, 2}, {26, FrameFootstep, 4, 0}, {55, FrameEffect, 1, 3},
    {55, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs01ExtraStride[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs01WeaponStrike[] = {
    {12, FrameVisibility, 1, 1}, {12, FrameDamage, 5, 5}, {12, FrameBeginAttack, 0, 0x10000},
    {17, FrameEndAttack, 1, 0}, {18, FrameEffect, 2, 3}, {18, FrameFootstep, 4, 0},
    {20, FrameEffect, 2, 2}, {23, FrameDamage, 10, 10}, {23, FrameBeginAttack, 2, 0x10000},
    {32, FrameRandomSound, 1, 0}, {34, FrameEffect, 2, 3}, {50, FrameEndAttack, 0, 0},
    {50, FrameEffect, 2, 2}, {50, FrameFootstep, 4, 0}, {73, FrameVisibility, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs01OpeningHit[] = {
    {1, FrameEnterEvent, 0, 0}, {1, FrameVisibility, 0, 0}, {5, FrameLeaveEvent, 0, 0},
    {9, FrameVoice, 15, 0}, {9, FrameRandomSound, 1, 0}, {9, FrameDamage, 5, 5},
    {9, FrameBeginAttack, 0x20000, 0x20000}, {14, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs01SecondHit[] = {
    {1, FrameVisibility, 0, 0}, {9, FrameVoice, 15, 0}, {9, FrameRandomSound, 1, 0},
    {9, FrameDamage, 6, 6}, {9, FrameBeginAttack, 0x20000, 0xa0000}, {30, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs01ThirdHit[] = {
    {1, FrameVisibility, 0, 0}, {20, FrameVoice, 15, 0}, {20, FrameRandomSound, 1, 0},
    {20, FrameDamage, 10, 10}, {20, FrameBeginAttack, 0x10000, 0xc0000},
    {25, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs01LastHit[] = {
    {1, FrameVisibility, 0, 0}, {23, FrameVoice, 15, 0}, {23, FrameRandomSound, 1, 0},
    {23, FrameDamage, 13, 13}, {23, FrameBeginAttack, 0x11001, 0x40000},
    {30, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs01GrabEvents[] = {
    {35, FrameVoice, 15, 0}, {40, FrameSound, 63, 0}, {49, FrameSound, 31, 0},
    {49, FrameSubjectVoice, 9, 0}, {70, FrameVoice, 17, 0}, {71, FrameSound, 67, 0},
    {82, FrameSound, 32, 0}, {82, FrameSubjectVoice, 9, 0}, {83, FrameUnpair, 0, 0},
    {90, FrameSound, 68, 0}, {90, FrameShake, 1, 0}, {156, FrameSound, 8, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs01CaptureEvents[] = {
    {3, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {3, FrameVoice, 15, 0},
    {8, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {8, FrameSound, 31, 0},
    {13, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {13, FrameVoice, 17, 0},
    {19, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {19, FrameSound, 31, 0},
    {26, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {26, FrameVoice, 16, 0},
    {30, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {30, FrameSound, 31, 0},
    {41, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {41, FrameVoice, 15, 0},
    {46, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {46, FrameSound, 31, 0},
    {52, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {52, FrameVoice, 17, 0},
    {58, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {58, FrameSound, 31, 0},
    {63, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {63, FrameVoice, 16, 0},
    {69, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {69, FrameSound, 31, 0},
    {74, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {74, FrameVoice, 15, 0},
    {79, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {79, FrameSound, 31, 0},
    {88, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {88, FrameVoice, 17, 0},
    {99, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {99, FrameSound, 31, 0},
    {103, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {103, FrameVoice, 16, 0},
    {107, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {107, FrameSound, 31, 0},
    {115, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {115, FrameVoice, 15, 0},
    {128, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {128, FrameSound, 31, 0},
    {141, FrameCallback, (unsigned)(unsigned long)bs01CaptureHit, 0},
    {143, FrameSound, 33, 0}, {145, FrameSound, 31, 0},
    {145, FrameSubjectVoice, 9, 0}, {164, FrameSound, 0xbbf, 0}, {198, FrameSound, 67, 0},
    {201, FrameSubjectVibrate, 100, 5}, {202, FrameSound, 32, 0},
    {202, FrameSubjectVoice, 9, 0}, {203, FrameNegative, 1, 15}, {224, FrameUnpair, 0, 0},
    {260, FrameVoice, 25, 1}, {263, FrameSound, 8, 0}, {-1, FrameEnd, ~0u, ~0u}
};

// The throw list continues directly into the separate frame 45 voice cue.
DATA_SECTION ActorFrameEvent bs01ThrowEvents[] = {
    {1, FrameVoice, 21, 1}, {1, FrameSound, 33, 0}, {1, FrameSound, 0x3eb, 0},
    {1, FrameSound, 32, 0}, {35, FrameSound, 24, 0}, {47, FrameSound, 67, 0},
    {47, FrameSound, 0x3e9, 0}, {50, FrameVoice, 22, 1}, {87, FrameSound, 28, 0},
    {87, FrameSound, 0x3ec, 0}, {88, FrameNegative, 1, 15}, {113, FrameUnpair, 0, 0},
    {113, FrameSound, 24, 0}, {126, FrameSound, 0xbbf, 0}, {150, FrameVoice, 23, 1},
    {204, FrameSound, 8, 0}, {45, FrameVoice, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent *bs01Events[] = {
    bs01Walk, bs01Run, bs01Walk,
    bs01Back, bs01StrafePositive, bs01StrafeNegative,
    bs01Walk, bs01WeaponStrike, bs01OpeningHit,
    bs01SecondHit, bs01ThirdHit, bs01LastHit,
    bs01GrabEvents, bs01CaptureEvents, bs01ThrowEvents,
    bs01OpeningHit, bs01ThrowEvents + 16, bs01ExtraStride
};
