#include "actor_cues.h"
#include "bs05_actions.h"
#include "em04_actions.h"
#include "em12_actions.h"
#include "gunshot.h"
#include "linkage.h"

// These lists are shared with actions that play them directly.
extern ActorFrameEvent bs22First[];
extern ActorFrameEvent bs22Back[];
extern ActorFrameEvent bs22Repeat[];
extern ActorFrameEvent bs22Strike[];
extern ActorFrameEvent bs22Finisher[];
extern ActorFrameEvent alternateSecond[];
extern ActorFrameEvent alternateSingleHit[];
extern ActorFrameEvent alternateDoubleHit[];
extern ActorFrameEvent em06AttackEvents[];
extern ActorFrameEvent defeatType67Events[];
extern ActorFrameEvent rikimaruFirst[];
extern ActorFrameEvent rikimaruSecond[];
extern ActorFrameEvent rikimaruThird[];
extern ActorFrameEvent rikimaruAltFinish[];
extern ActorFrameEvent rikimaruAltLunge[];
extern ActorFrameEvent bs10SlideEvents[];
extern ActorFrameEvent ayameFirst[];
extern ActorFrameEvent ayameSecond[];
extern ActorFrameEvent ayameThird[];

DATA_SECTION ActorFrameEvent bs06Type31Walk[] = {
    {43, FrameEffect, 1, 2}, {43, FrameFootstep, 2, 0}, {85, FrameEffect, 1, 3},
    {85, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs06Type31Run[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs06Type31Back[] = {
    {30, FrameEffect, 1, 3}, {30, FrameFootstep, 2, 0}, {57, FrameEffect, 1, 2},
    {57, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs06Type31StrafePositive[] = {
    {28, FrameEffect, 1, 3}, {28, FrameFootstep, 2, 0}, {55, FrameEffect, 1, 2},
    {55, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs06Type31StrafeNegative[] = {
    {26, FrameEffect, 1, 2}, {26, FrameFootstep, 4, 0}, {55, FrameEffect, 1, 3},
    {55, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs06Type31Footsteps17[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs06Type31Empty7[] = {
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs06Type31Strike8[] = {
    {9, FrameVoice, 15, 0}, {9, FrameDamage, 5, 5}, {9, FrameBeginAttack, 0, 0x20000},
    {13, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs06Type31Strike9[] = {
    {23, FrameVoice, 15, 0}, {23, FrameDamage, 10, 10},
    {23, FrameBeginAttack, 0x1000, 0xa0000}, {27, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs06Type31Voice10[] = {
    {2, FrameSound, 26, 0}, {4, FrameVoice, 22, 0}, {50, FrameSound, 52, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs06Type31Voice11[] = {
    {2, FrameSound, 26, 0}, {4, FrameVoice, 21, 0}, {50, FrameSound, 52, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs06Type31Voice16[] = {
    {80, FrameVoice, 5, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs18Type32Walk[] = {
    {35, FrameEffect, 1, 2}, {35, FrameFootstep, 2, 0}, {98, FrameEffect, 1, 3},
    {98, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs18Type32Run[] = {
    {12, FrameEffect, 1, 2}, {12, FrameFootstep, 4, 0}, {28, FrameEffect, 1, 3},
    {28, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs18Type32StrafePositive[] = {
    {8, FrameEffect, 1, 3}, {8, FrameFootstep, 2, 0}, {24, FrameEffect, 1, 2},
    {24, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs18Type32StrafeNegative[] = {
    {20, FrameEffect, 1, 2}, {20, FrameFootstep, 2, 0}, {34, FrameEffect, 1, 3},
    {34, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs18Type32Strike7[] = {
    {4, FrameVisibility, 1, 1}, {20, FrameRandomSound, 4, 0}, {20, FrameDamage, 14, 14},
    {20, FrameBeginAttack, 0, 0x10000}, {21, FrameVoice, 16, 0}, {24, FrameSound, 57, 0},
    {30, FrameEffect, 1, 3}, {30, FrameFootstep, 2, 0}, {37, FrameDamage, 5, 5},
    {37, FrameBeginAttack, 0, 0x10000}, {60, FrameEndAttack, 0, 0},
    {94, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs18Type32Voice9[] = {
    {24, FrameSound, 0xc39, 0}, {46, FrameVoice, 23, 0}, {94, FrameVoice, 24, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs18Type32Sounds10[] = {
    {1, FrameSound, 0xc34, 0}, {1, FrameJointEffect, 60, 0}, {1, FrameShake, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs18Type32Footsteps11[] = {
    {0, FrameRandomSound, 4, 0}, {0, FrameJointEffect, 60, 0}, {0, FrameShake, 1, 0},
    {30, FrameEffect, 1, 2}, {30, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs18Type32Footsteps12[] = {
    {10, FrameVisibility, 1, 1}, {19, FrameSound, 56, 0}, {45, FrameVisibility, 1, 0},
    {60, FrameEffect, 1, 2}, {60, FrameFootstep, 2, 0}, {62, FrameSound, 0xc39, 0},
    {90, FrameVoice, 19, 0}, {175, FrameSound, 0xc34, 0}, {197, FrameEffect, 1, 2},
    {197, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs18Type32Strike14[] = {
    {1, FrameBeginGuard, 0, 0}, {10, FrameVisibility, 1, 1}, {13, FrameVoice, 17, 0},
    {13, FrameDamage, 10, 10}, {13, FrameBeginAttack, 0x100001, 0x10000},
    {13, FrameSound, 58, 0}, {14, FrameEndGuard, 0, 0}, {18, FrameEndAttack, 0, 0},
    {20, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs18Type32Strike13[] = {
    {10, FrameVoice, 21, 0}, {10, FrameVisibility, 1, 1}, {34, FrameBeginGuard, 0, 0},
    {35, FrameSound, 61, 0}, {36, FrameDamage, 5, 150}, {36, FrameBeginAttack, 0x200, 0x10000},
    {41, FrameEndAttack, 0, 0}, {44, FrameEndGuard, 0, 0}, {60, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs18Type32GrabShots[] = {
    {77, FrameSound, 0xc34, 0},
    {77, FrameCallback, (unsigned)(unsigned long)shootHeldActor, 0}, {77, FrameShake, 0, 0},
    {85, FrameVoice, 22, 0}, {90, FrameSound, 0xc34, 0},
    {90, FrameCallback, (unsigned)(unsigned long)shootHeldActor, 0}, {90, FrameShake, 0, 0},
    {103, FrameSound, 0xc34, 0},
    {103, FrameCallback, (unsigned)(unsigned long)shootHeldActor, 0}, {103, FrameShake, 0, 0},
    {116, FrameSound, 0xc34, 0},
    {116, FrameCallback, (unsigned)(unsigned long)shootHeldActor, 0}, {116, FrameShake, 0, 0},
    {119, FrameSound, 0xc34, 0},
    {119, FrameCallback, (unsigned)(unsigned long)shootHeldActor, 0}, {119, FrameShake, 0, 0},
    {147, FrameUnpair, 0, 0}, {263, FrameSound, 0xc39, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs18Type32Voice16[] = {
    {34, FrameSound, 0xc34, 0}, {62, FrameVoice, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs08Type33Strike11[] = {
    {34, FrameVisibility, 1, 1}, {43, FrameEffect, 1, 3}, {43, FrameFootstep, 2, 0},
    {45, FrameVoice, 17, 0}, {45, FrameDamage, 15, 15},
    {45, FrameBeginAttack, 0x100000, 0x10000}, {46, FrameSound, 58, 0},
    {51, FrameEndAttack, 0, 0}, {82, FrameEffect, 1, 2}, {82, FrameFootstep, 2, 0},
    {84, FrameDamage, 20, 20}, {84, FrameBeginAttack, 1, 0x10000}, {85, FrameSound, 57, 0},
    {100, FrameEndAttack, 0, 0}, {128, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs08Type33Strike12[] = {
    {30, FrameSound, 70, 0}, {42, FrameSound, 70, 0}, {57, FrameVoice, 25, 0},
    {113, FrameDamage, 25, 25}, {114, FrameBeginAttack, 0x20091, 0xa0000},
    {128, FrameEndAttack, 0, 0}, {130, FrameEffect, 2, 17}, {132, FrameFootstep, 8, 0},
    {134, FrameShake, 0, 0}, {138, FrameEffect, 2, 23}, {140, FrameEffect, 2, 28},
    {145, FrameEffect, 2, 23}, {148, FrameEffect, 2, 28}, {151, FrameEffect, 2, 9},
    {160, FrameEffect, 2, 9}, {175, FrameEffect, 2, 9}, {196, FrameVoice, 26, 0},
    {216, FrameEffect, 1, 3}, {216, FrameFootstep, 2, 0}, {226, FrameEffect, 1, 2},
    {226, FrameFootstep, 2, 0}, {232, FrameEffect, 1, 3}, {232, FrameFootstep, 2, 0},
    {240, FrameEffect, 1, 2}, {240, FrameFootstep, 2, 0}, {254, FrameEffect, 1, 3},
    {254, FrameFootstep, 2, 0}, {266, FrameEffect, 1, 2}, {266, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs08Type33Footsteps13[] = {
    {0, FrameShake, 0, 0}, {2, FrameEndAttack, 0, 0}, {31, FrameEffect, 1, 3},
    {31, FrameFootstep, 2, 0}, {32, FrameVoice, 27, 0}, {56, FrameEffect, 1, 3},
    {56, FrameFootstep, 2, 0}, {85, FrameEffect, 1, 3}, {85, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs08Type33Strike14[] = {
    {23, FrameVoice, 23, 0}, {23, FrameVisibility, 1, 1}, {25, FrameDamage, 25, 25},
    {25, FrameBeginAttack, 0x91, 0x10000}, {25, FrameEffect, 1, 2}, {25, FrameFootstep, 2, 0},
    {27, FrameSound, 58, 0}, {35, FrameEndAttack, 0, 0}, {145, FrameVisibility, 1, 0},
    {168, FrameEffect, 1, 3}, {168, FrameFootstep, 2, 0}, {188, FrameEffect, 1, 2},
    {188, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs08Type33Footsteps16[] = {
    {5, FrameVoice, 21, 0}, {63, FrameFootstep, 2, 0}, {74, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs08Type33Footsteps17[] = {
    {83, FrameEffect, 1, 3}, {83, FrameFootstep, 2, 0}, {102, FrameVoice, 24, 0},
    {190, FrameEffect, 1, 2}, {190, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs08Type33Animation189[] = {
    {26, FrameVoice, 19, 0}, {40, FrameSound, 32, 0}, {63, FrameEffect, 1, 2},
    {63, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs10Type36Sounds12[] = {
    {1, FrameEnterEvent, 0, 0}, {5, FrameLeaveEvent, 0, 0}, {7, FrameRandomSound, 4, 0},
    {7, FrameSound, 28, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs11Type37Walk[] = {
    {3, FrameEffect, 1, 3}, {3, FrameSound, 0xd5e, 0}, {3, FrameShake, 0, 0},
    {3, FrameOriginalVibrate, 60, 5}, {39, FrameEffect, 1, 2}, {39, FrameSound, 0xd5e, 0},
    {39, FrameShake, 0, 0}, {39, FrameOriginalVibrate, 60, 5}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs11Type37Run[] = {
    {5, FrameEffect, 1, 2}, {5, FrameSound, 0xd5e, 0}, {5, FrameShake, 0, 0},
    {5, FrameOriginalVibrate, 60, 5}, {24, FrameEffect, 1, 3}, {24, FrameSound, 0xd5e, 0},
    {24, FrameShake, 0, 0}, {24, FrameOriginalVibrate, 60, 5}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs11Type37Back[] = {
    {43, FrameEffect, 1, 3}, {43, FrameSound, 0xd5e, 0}, {43, FrameShake, 0, 0},
    {43, FrameOriginalVibrate, 60, 5}, {78, FrameEffect, 1, 2}, {78, FrameSound, 0xd5e, 0},
    {78, FrameShake, 0, 0}, {78, FrameOriginalVibrate, 60, 5}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs11Type37StrafePositive[] = {
    {28, FrameEffect, 1, 3}, {28, FrameSound, 0xd5e, 0}, {28, FrameShake, 0, 0},
    {28, FrameOriginalVibrate, 60, 5}, {55, FrameEffect, 1, 2}, {55, FrameSound, 0xd5e, 0},
    {55, FrameShake, 0, 0}, {55, FrameOriginalVibrate, 60, 5}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs11Type37StrafeNegative[] = {
    {26, FrameEffect, 1, 2}, {26, FrameSound, 0xd5e, 0}, {28, FrameShake, 0, 0},
    {28, FrameOriginalVibrate, 60, 5}, {55, FrameEffect, 1, 3}, {55, FrameSound, 0xd5e, 0},
    {55, FrameShake, 0, 0}, {55, FrameOriginalVibrate, 60, 5}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs11Type37Effects17[] = {
    {14, FrameEffect, 1, 2}, {14, FrameSound, 0xd5e, 0}, {14, FrameShake, 0, 0},
    {14, FrameOriginalVibrate, 60, 5}, {27, FrameEffect, 1, 3}, {27, FrameSound, 0xd5e, 0},
    {27, FrameShake, 0, 0}, {27, FrameOriginalVibrate, 60, 5}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs11Type37Voice7[] = {
    {5, FrameVisibility, 1, 1}, {5, FrameSound, 63, 0}, {5, FrameVoice, 15, 0},
    {18, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs11Type37Strike9[] = {
    {52, FrameVoice, 15, 0}, {52, FrameDamage, 24, 100}, {52, FrameBeginAttack, 0x43, 0x10000},
    {52, FrameVisibility, 1, 1}, {52, FrameSound, 63, 0}, {58, FrameShake, 2, 0},
    {59, FrameEndAttack, 0, 0}, {59, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs11Type37Voice10[] = {
    {5, FrameVisibility, 1, 1}, {5, FrameVoice, 15, 0}, {26, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs11Type37Strike11[] = {
    {27, FrameVisibility, 1, 1}, {27, FrameSound, 63, 0}, {27, FrameVoice, 15, 0},
    {27, FrameDamage, 20, 100}, {27, FrameBeginAttack, 0x51, 0x10000},
    {34, FrameEndAttack, 0, 0}, {34, FrameVisibility, 1, 0}, {99, FrameVisibility, 1, 1},
    {99, FrameSound, 63, 0}, {99, FrameVoice, 15, 0}, {99, FrameDamage, 15, 100},
    {99, FrameBeginAttack, 0x51, 0x10000}, {106, FrameEndAttack, 0, 0},
    {107, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs11Type37Strike12[] = {
    {7, FrameVisibility, 1, 1}, {7, FrameSound, 63, 0}, {7, FrameVoice, 15, 0},
    {57, FrameSound, 63, 0}, {57, FrameDamage, 30, 100},
    {57, FrameBeginAttack, 0x280, 0x10000}, {63, FrameEndAttack, 0, 0},
    {63, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs11Type37Sounds13[] = {
    {0, FrameVisibility, 1, 0}, {46, FrameShake, 0, 0}, {152, FrameShake, 2, 0},
    {249, FrameSound, 29, 0}, {249, FrameSound, 30, 0}, {-1, FrameEnd, ~0u, ~0u}
};

// Slot 16 starts ten events into slot 14. The frame number drops from 157 to 70.
DATA_SECTION ActorFrameEvent bs11Type37GrabSounds[] = {
    {3, FrameSound, 0x3eb, 0}, {80, FrameSound, 0xd0b, 0}, {80, FrameSound, 63, 0},
    {85, FrameSound, 4, 0}, {85, FrameSound, 0x3e9, 0}, {102, FrameSound, 63, 0},
    {152, FrameSound, 63, 0}, {157, FrameSound, 28, 0}, {157, FrameShake, 2, 0},
    {157, FrameSubjectVibrate, 110, 15}, {70, FrameVoice, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl20Type83Strike8[] = {
    {10, FrameVoice, 15, 0}, {10, FrameRandomSound, 1, 0}, {11, FrameEffect, 1, 3},
    {11, FrameFootstep, 2, 0}, {13, FrameDamage, 7, 7},
    {13, FrameBeginAttack, 0x100000, 0x10000}, {13, FrameVisibility, 1, 1},
    {13, FrameEffect, 1, 2}, {16, FrameEndAttack, 0, 0}, {17, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl20Type83Strike9[] = {
    {10, FrameRandomSound, 2, 1}, {16, FrameVoice, 16, 0}, {16, FrameVisibility, 1, 1},
    {18, FrameDamage, 10, 10}, {18, FrameBeginAttack, 0x100000, 0x10000},
    {18, FrameEffect, 1, 2}, {18, FrameFootstep, 4, 0}, {19, FrameEffect, 1, 2},
    {21, FrameEndAttack, 0, 0}, {22, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl20Type83Strike10[] = {
    {23, FrameVisibility, 1, 1}, {28, FrameEffect, 1, 3}, {28, FrameFootstep, 2, 0},
    {29, FrameDamage, 10, 10}, {29, FrameBeginAttack, 1, 0x10000}, {30, FrameVoice, 17, 0},
    {30, FrameEffect, 1, 2}, {30, FrameRandomSound, 2, 0}, {32, FrameEndAttack, 0, 0},
    {32, FrameShake, 1, 0}, {38, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl20Type83Strike11[] = {
    {5, FrameEffect, 1, 2}, {5, FrameFootstep, 2, 0}, {10, FrameEffect, 1, 3},
    {12, FrameEffect, 1, 3}, {14, FrameDamage, 10, 10},
    {14, FrameBeginAttack, 0x1a11009, 0x40000}, {15, FrameEffect, 1, 3},
    {19, FrameFootstep, 2, 0}, {21, FrameSound, 63, 0}, {21, FrameVoice, 17, 0},
    {22, FrameEffect, 1, 3}, {24, FrameEndAttack, 0, 0}, {31, FrameEffect, 1, 3},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl20Type83Strike12[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 2, 0}, {19, FrameEffect, 1, 3},
    {23, FrameEffect, 1, 3}, {25, FrameDamage, 15, 15},
    {25, FrameBeginAttack, 0xa10008, 0xc0000}, {26, FrameEffect, 1, 3},
    {28, FrameFootstep, 2, 0}, {30, FrameSound, 63, 0}, {30, FrameVoice, 17, 0},
    {31, FrameEffect, 1, 3}, {37, FrameEndAttack, 0, 0}, {40, FrameEffect, 1, 3},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl20Type83Strike13[] = {
    {12, FrameVisibility, 1, 1}, {12, FrameDamage, 7, 7}, {12, FrameBeginAttack, 1, 0x10000},
    {14, FrameRandomSound, 2, 0}, {19, FrameEffect, 1, 2}, {19, FrameFootstep, 2, 0},
    {20, FrameVoice, 17, 0}, {21, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl20Type83Strike14[] = {
    {20, FrameVisibility, 1, 1}, {20, FrameDamage, 15, 15}, {20, FrameBeginAttack, 5, 0x10000},
    {22, FrameRandomSound, 2, 0}, {22, FrameEffect, 1, 2}, {22, FrameFootstep, 2, 0},
    {28, FrameEffect, 1, 2}, {30, FrameVoice, 17, 0}, {34, FrameEffect, 1, 3},
    {42, FrameEndAttack, 0, 0}, {42, FrameVisibility, 1, 0}, {65, FrameEffect, 1, 2},
    {65, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl20Type83Strike7[] = {
    {1, FrameVisibility, 1, 1}, {18, FrameEffect, 2, 3}, {18, FrameFootstep, 4, 0},
    {20, FrameEffect, 2, 2}, {23, FrameDamage, 10, 10}, {23, FrameBeginAttack, 2, 0x10000},
    {32, FrameRandomSound, 1, 0}, {34, FrameEffect, 2, 3}, {50, FrameEndAttack, 0, 0},
    {50, FrameEffect, 2, 2}, {50, FrameFootstep, 4, 0}, {60, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl01Type84Strike8[] = {
    {2, FrameVisibility, 1, 1}, {5, FrameEffect, 1, 2}, {5, FrameFootstep, 4, 0},
    {7, FrameEffect, 1, 3}, {10, FrameRandomSound, 1, 0}, {12, FrameDamage, 8, 8},
    {12, FrameBeginAttack, 0x100000, 0x90000}, {15, FrameSound, 0xcbf, 0},
    {16, FrameEndAttack, 0, 0}, {26, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl01Type84Strike9[] = {
    {2, FrameVisibility, 1, 1}, {4, FrameDamage, 7, 7},
    {4, FrameBeginAttack, 0x100000, 0x10000}, {5, FrameEffect, 1, 2},
    {8, FrameRandomSound, 1, 0}, {11, FrameEndAttack, 0, 0}, {15, FrameSound, 0xcc0, 0},
    {22, FrameEffect, 1, 3}, {22, FrameFootstep, 4, 0}, {36, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl01Type84Strike12[] = {
    {21, FrameVisibility, 1, 1}, {21, FrameDamage, 15, 15}, {21, FrameBeginAttack, 1, 0x10000},
    {22, FrameEffect, 1, 3}, {23, FrameSound, 0xcc1, 0}, {27, FrameEndAttack, 0, 0},
    {27, FrameEffect, 1, 2}, {28, FrameVisibility, 1, 0}, {47, FrameEffect, 4, 1},
    {70, FrameEffect, 4, 1}, {70, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl01Type84Strike10[] = {
    {10, FrameVisibility, 1, 1}, {11, FrameDamage, 10, 10},
    {11, FrameBeginAttack, 0x100001, 0x10000}, {13, FrameRandomSound, 1, 0},
    {15, FrameEndAttack, 0, 0}, {20, FrameEffect, 1, 3}, {20, FrameFootstep, 4, 0},
    {21, FrameSound, 0xcbf, 0}, {23, FrameEffect, 1, 2}, {36, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl01Type84Strike11[] = {
    {17, FrameVisibility, 1, 1}, {17, FrameDamage, 12, 12}, {17, FrameBeginAttack, 1, 0x10000},
    {21, FrameSound, 0xcc1, 0}, {22, FrameDamage, 12, 12}, {22, FrameBeginAttack, 1, 0x10000},
    {23, FrameRandomSound, 1, 1}, {25, FrameEndAttack, 0, 0}, {26, FrameVisibility, 1, 0},
    {30, FrameEffect, 4, 1}, {30, FrameFootstep, 6, 0}, {30, FrameShake, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl01Type84Strike7[] = {
    {17, FrameEffect, 2, 3}, {17, FrameFootstep, 4, 0}, {18, FrameVisibility, 1, 1},
    {21, FrameDamage, 12, 12}, {21, FrameBeginAttack, 2, 0x10000},
    {25, FrameRandomSound, 1, 1}, {26, FrameEffect, 2, 2}, {26, FrameFootstep, 4, 0},
    {38, FrameEffect, 2, 3}, {38, FrameFootstep, 4, 0}, {40, FrameEndAttack, 0, 0},
    {48, FrameVisibility, 1, 0}, {50, FrameEffect, 2, 2}, {50, FrameFootstep, 4, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl02Type85Strike8[] = {
    {6, FrameEffect, 1, 3}, {10, FrameSound, 58, 0}, {10, FrameSound, 0xcda, 0},
    {13, FrameEffect, 1, 2}, {13, FrameFootstep, 4, 0}, {14, FrameDamage, 7, 7},
    {14, FrameBeginAttack, 0xa00000, 0x20000}, {19, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl02Type85Strike9[] = {
    {13, FrameEffect, 1, 3}, {13, FrameFootstep, 4, 0}, {16, FrameDamage, 10, 10},
    {16, FrameBeginAttack, 0xa00000, 0xa0000}, {16, FrameSound, 57, 0},
    {16, FrameSound, 0xcda, 0}, {22, FrameEndAttack, 0, 0}, {57, FrameEffect, 1, 3},
    {57, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl02Type85Strike10[] = {
    {12, FrameSound, 65, 0}, {14, FrameEffect, 2, 3}, {14, FrameFootstep, 4, 0},
    {14, FrameSound, 57, 0}, {14, FrameSound, 0xcdb, 0},
    {17, FrameBeginAttack, 0xa00001, 0x20000}, {21, FrameShake, 1, 0},
    {21, FrameVibrate, 100, 30}, {25, FrameEndAttack, 0, 0}, {28, FrameEffect, 2, 2},
    {28, FrameFootstep, 4, 0}, {29, FrameEffect, 2, 3}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl02Type85Strike11[] = {
    {11, FrameBeginAttack, 0xa00010, 0x20000}, {12, FrameSound, 65, 0},
    {14, FrameEffect, 2, 3}, {14, FrameFootstep, 4, 0}, {14, FrameSound, 57, 0},
    {14, FrameSound, 0xcdb, 0}, {18, FrameShake, 1, 0}, {18, FrameVibrate, 100, 30},
    {22, FrameEndAttack, 0, 0}, {26, FrameEffect, 2, 2}, {26, FrameFootstep, 4, 0},
    {44, FrameEffect, 2, 3}, {44, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl02Type85Strike12[] = {
    {11, FrameBeginAttack, 0xa00010, 0x20000}, {12, FrameSound, 65, 0},
    {14, FrameEffect, 2, 3}, {14, FrameFootstep, 4, 0}, {14, FrameSound, 57, 0},
    {14, FrameSound, 0xcdb, 0}, {18, FrameShake, 1, 0}, {18, FrameVibrate, 100, 30},
    {22, FrameEndAttack, 0, 0}, {26, FrameEffect, 2, 2}, {26, FrameFootstep, 4, 0},
    {44, FrameEffect, 2, 3}, {44, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl02Type85Strike7[] = {
    {2, FrameSound, 67, 0}, {16, FrameDamage, 20, 20}, {16, FrameBeginAttack, 1, 0x30000},
    {22, FrameSound, 65, 0}, {26, FrameDamage, 10, 10},
    {26, FrameBeginAttack, 0x21000, 0x30000}, {32, FrameSound, 16, 0},
    {32, FrameSound, 0xcdb, 0}, {46, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs13Type39Walk[] = {
    {58, FrameEffect, 1, 2}, {58, FrameFootstep, 2, 0}, {108, FrameEffect, 1, 3},
    {108, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs13Type39Run[] = {
    {18, FrameEffect, 1, 2}, {18, FrameFootstep, 4, 0}, {33, FrameEffect, 1, 3},
    {33, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs13Type39Forward[] = {
    {30, FrameEffect, 1, 3}, {30, FrameFootstep, 2, 0}, {61, FrameEffect, 1, 2},
    {61, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs13Type39Back[] = {
    {40, FrameEffect, 1, 2}, {40, FrameFootstep, 2, 0}, {83, FrameEffect, 1, 3},
    {83, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs13Type39StrafePositive[] = {
    {15, FrameEffect, 1, 2}, {15, FrameFootstep, 2, 0}, {61, FrameEffect, 1, 3},
    {61, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs13Type39StrafeNegative[] = {
    {12, FrameEffect, 1, 3}, {12, FrameFootstep, 2, 0}, {59, FrameEffect, 1, 2},
    {59, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs13Type39Strike8[] = {
    {2, FrameVisibility, 1, 1}, {10, FrameRandomSound, 1, 0}, {10, FrameVoice, 15, 0},
    {10, FrameDamage, 8, 8}, {10, FrameBeginAttack, 0x100000, 0x10000},
    {18, FrameEndAttack, 0, 0}, {31, FrameDamage, 10, 10},
    {31, FrameBeginAttack, 0x100000, 0x10000}, {42, FrameEndAttack, 0, 0},
    {42, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs13Type39Strike9[] = {
    {26, FrameVisibility, 1, 1}, {45, FrameRandomSound, 2, 0}, {45, FrameVoice, 15, 0},
    {45, FrameDamage, 6, 6}, {48, FrameBeginAttack, 0x100001, 0x10000},
    {61, FrameEndAttack, 0, 0}, {69, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs13Type39Strike10[] = {
    {1, FrameVisibility, 1, 1}, {2, FrameRandomSound, 2, 0}, {2, FrameVoice, 15, 0},
    {3, FrameDamage, 17, 17}, {4, FrameBeginAttack, 3, 0x10000}, {19, FrameEndAttack, 0, 0},
    {55, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs13Type39Footsteps17[] = {
    {18, FrameEffect, 1, 2}, {18, FrameFootstep, 4, 0}, {33, FrameEffect, 1, 3},
    {33, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs19Type45Walk[] = {
    {58, FrameEffect, 1, 2}, {58, FrameFootstep, 2, 0}, {108, FrameEffect, 1, 3},
    {108, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs19Type45Run[] = {
    {18, FrameEffect, 1, 2}, {18, FrameFootstep, 4, 0}, {33, FrameEffect, 1, 3},
    {33, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs19Type45Forward[] = {
    {30, FrameEffect, 1, 3}, {30, FrameFootstep, 2, 0}, {61, FrameEffect, 1, 2},
    {61, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs19Type45Back[] = {
    {40, FrameEffect, 1, 2}, {40, FrameFootstep, 2, 0}, {83, FrameEffect, 1, 3},
    {83, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs19Type45StrafePositive[] = {
    {15, FrameEffect, 1, 2}, {15, FrameFootstep, 2, 0}, {61, FrameEffect, 1, 3},
    {61, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs19Type45StrafeNegative[] = {
    {12, FrameEffect, 1, 3}, {12, FrameFootstep, 2, 0}, {59, FrameEffect, 1, 2},
    {59, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs19Type45Strike8[] = {
    {1, FrameBeginGuard, 0, 0}, {2, FrameVisibility, 1, 1}, {10, FrameRandomSound, 1, 0},
    {10, FrameVoice, 15, 0}, {10, FrameDamage, 10, 10}, {10, FrameBeginAttack, 0, 0x10000},
    {14, FrameEndGuard, 0, 0}, {18, FrameEndAttack, 0, 0}, {31, FrameDamage, 14, 14},
    {31, FrameBeginAttack, 0x41, 0x10000}, {42, FrameEndAttack, 0, 0},
    {42, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs19Type45Strike9[] = {
    {1, FrameBeginGuard, 0, 0}, {26, FrameVisibility, 1, 1}, {45, FrameRandomSound, 2, 0},
    {45, FrameVoice, 15, 0}, {45, FrameDamage, 14, 14}, {48, FrameBeginAttack, 0, 0x10000},
    {56, FrameEndGuard, 0, 0}, {61, FrameEndAttack, 0, 0}, {69, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs19Type45Strike10[] = {
    {1, FrameVisibility, 1, 1}, {2, FrameRandomSound, 2, 0}, {2, FrameVoice, 15, 0},
    {3, FrameDamage, 18, 18}, {4, FrameBeginAttack, 0x43, 0x10000}, {19, FrameEndAttack, 0, 0},
    {55, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs19Type45Footsteps17[] = {
    {18, FrameEffect, 1, 2}, {18, FrameFootstep, 4, 0}, {33, FrameEffect, 1, 3},
    {33, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs19Type45Strike14[] = {
    {37, FrameVoice, 19, 0}, {37, FrameDamage, 5, 5}, {37, FrameBeginAttack, 0x280, 0x70000},
    {55, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs19Type45Grab15[] = {
    {1, FrameSound, 67, 0}, {2, FrameSound, 0x3ec, 0}, {83, FrameSound, 0xf27, 0},
    {148, FrameVoice, 21, 0}, {148, FrameShake, 0, 0}, {148, FrameSubjectVibrate, 100, 8},
    {148, FrameParamCallback, (unsigned)(unsigned long)bs05CaptureHit, 3},
    {148, FrameSound, 4, 0}, {148, FrameSound, 0x3eb, 0}, {148, FrameCutEffect, 20, 0},
    {187, FrameVoice, 21, 0}, {187, FrameShake, 0, 0}, {187, FrameSubjectVibrate, 100, 8},
    {187, FrameParamCallback, (unsigned)(unsigned long)bs05CaptureHit, 3},
    {187, FrameSound, 4, 0}, {187, FrameSound, 0x3eb, 0}, {187, FrameCutEffect, 20, 0},
    {226, FrameVoice, 21, 0}, {226, FrameShake, 0, 0}, {226, FrameSubjectVibrate, 100, 8},
    {226, FrameParamCallback, (unsigned)(unsigned long)bs05CaptureHit, 3},
    {226, FrameSound, 4, 0}, {226, FrameSound, 0x3eb, 0}, {226, FrameCutEffect, 20, 0},
    {273, FrameVoice, 22, 0}, {273, FrameShake, 0, 0}, {273, FrameSubjectVibrate, 100, 8},
    {273, FrameParamCallback, (unsigned)(unsigned long)bs05CaptureHit, 6},
    {273, FrameSound, 31, 0}, {273, FrameSound, 0x3ec, 0}, {320, FrameShake, 2, 0},
    {320, FrameSubjectVibrate, 110, 10},
    {320, FrameParamCallback, (unsigned)(unsigned long)bs05CaptureHit, 15},
    {320, FrameSound, 31, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104Walk[] = {
    {43, FrameEffect, 1, 2}, {43, FrameFootstep, 2, 0}, {85, FrameEffect, 1, 3},
    {85, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104Run[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104Back[] = {
    {30, FrameEffect, 1, 3}, {30, FrameFootstep, 2, 0}, {57, FrameEffect, 1, 2},
    {57, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104StrafePositive[] = {
    {28, FrameEffect, 1, 3}, {28, FrameFootstep, 2, 0}, {55, FrameEffect, 1, 2},
    {55, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104StrafeNegative[] = {
    {26, FrameEffect, 1, 2}, {26, FrameFootstep, 4, 0}, {55, FrameEffect, 1, 3},
    {55, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104Footsteps17[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104Strike8[] = {
    {12, FrameVisibility, 1, 1}, {14, FrameDamage, 5, 5},
    {14, FrameBeginAttack, 0x100000, 0x90000}, {14, FrameVoice, 15, 0},
    {15, FrameRandomSound, 1, 0}, {18, FrameEndAttack, 0, 0}, {20, FrameVisibility, 1, 0},
    {27, FrameVisibility, 1, 1}, {28, FrameDamage, 5, 5},
    {28, FrameBeginAttack, 0x100000, 0x10000}, {29, FrameRandomSound, 1, 0},
    {29, FrameVoice, 15, 0}, {32, FrameEndAttack, 0, 0}, {37, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104Strike9[] = {
    {14, FrameVisibility, 1, 1}, {15, FrameDamage, 5, 5},
    {15, FrameBeginAttack, 0x100000, 0x10000}, {16, FrameRandomSound, 1, 0},
    {16, FrameVoice, 15, 0}, {18, FrameEndAttack, 0, 0}, {26, FrameDamage, 5, 5},
    {26, FrameBeginAttack, 0x100000, 0x10000}, {27, FrameRandomSound, 1, 0},
    {27, FrameVoice, 15, 0}, {30, FrameEndAttack, 0, 0}, {38, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104Strike10[] = {
    {20, FrameVisibility, 1, 1}, {25, FrameDamage, 10, 10},
    {25, FrameBeginAttack, 0x100001, 0x10000}, {25, FrameVoice, 16, 0},
    {26, FrameRandomSound, 2, 0}, {30, FrameEndAttack, 0, 0}, {38, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104Strike7[] = {
    {15, FrameVisibility, 1, 1}, {17, FrameSound, 58, 0}, {17, FrameVoice, 15, 0},
    {17, FrameDamage, 5, 5}, {17, FrameBeginAttack, 0x100000, 0x90000},
    {22, FrameEndAttack, 0, 0}, {25, FrameVisibility, 1, 0}, {29, FrameVisibility, 1, 1},
    {35, FrameDamage, 15, 15}, {35, FrameBeginAttack, 0x100002, 0x10000},
    {35, FrameVoice, 16, 0}, {36, FrameSound, 57, 0}, {50, FrameEndAttack, 0, 0},
    {58, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104Strike12[] = {
    {6, FrameVisibility, 1, 1}, {8, FrameVoice, 15, 0}, {9, FrameDamage, 12, 12},
    {9, FrameBeginAttack, 9, 0xa0000}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104Voice13[] = {
    {2, FrameVoice, 21, 0}, {15, FrameVisibility, 1, 1}, {60, FrameVisibility, 1, 0},
    {67, FrameSound, 29, 0}, {75, FrameSound, 57, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104Strike14[] = {
    {1, FrameDamage, 5, 5}, {1, FrameBeginAttack, 0x280, 0x70000}, {20, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104Grab15[] = {
    {7, FrameSound, 59, 0}, {20, FramePoem, 0, 0}, {228, FrameSound, 61, 0},
    {237, FrameSubjectVoice, 11, 0},
    {255, FrameParamCallback, (unsigned)(unsigned long)bs05CaptureHit, 40},
    {255, FrameCutEffect, 20, 2}, {255, FrameSound, 1, 0}, {277, FrameVoice, 22, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs21Type104Voice16[] = {
    {10, FrameVoice, 4, 0}, {31, FrameSound, 59, 0}, {36, FrameSound, 29, 0},
    {62, FrameSound, 58, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs22Type105Walk[] = {
    {43, FrameEffect, 1, 2}, {43, FrameFootstep, 2, 0}, {85, FrameEffect, 1, 3},
    {85, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs22Type105Run[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs22Type105Back[] = {
    {30, FrameEffect, 1, 3}, {30, FrameFootstep, 2, 0}, {57, FrameEffect, 1, 2},
    {57, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs22Type105StrafePositive[] = {
    {28, FrameEffect, 1, 3}, {28, FrameFootstep, 2, 0}, {55, FrameEffect, 1, 2},
    {55, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs22Type105StrafeNegative[] = {
    {26, FrameEffect, 1, 2}, {26, FrameFootstep, 4, 0}, {55, FrameEffect, 1, 3},
    {55, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs22Type105Footsteps17[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs22Type105Strike7[] = {
    {12, FrameSound, 29, 0}, {17, FrameVisibility, 1, 1}, {20, FrameDamage, 15, 15},
    {20, FrameBeginAttack, 0x100002, 0x10000}, {22, FrameSound, 16, 0},
    {31, FrameEndAttack, 0, 0}, {34, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs22Type105Strike15[] = {
    {6, FrameVisibility, 1, 1}, {8, FrameVoice, 15, 0}, {9, FrameDamage, 12, 12},
    {9, FrameBeginAttack, 9, 0x10000}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs22Type105Voice16[] = {
    {64, FrameVoice, 4, 0}, {185, FrameSound, 29, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type46Walk[] = {
    {5, FrameEffect, 1, 2}, {5, FrameFootstep, 2, 0}, {47, FrameEffect, 1, 3},
    {47, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type46Run[] = {
    {2, FrameEffect, 1, 2}, {2, FrameFootstep, 4, 0}, {22, FrameEffect, 1, 3},
    {22, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type46Forward[] = {
    {12, FrameEffect, 1, 2}, {12, FrameFootstep, 2, 0}, {14, FrameFootstep, 9, 0},
    {16, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type46Back[] = {
    {28, FrameEffect, 1, 2}, {28, FrameFootstep, 2, 0}, {30, FrameFootstep, 9, 0},
    {32, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type46StrafePositive[] = {
    {32, FrameEffect, 1, 2}, {32, FrameFootstep, 2, 0}, {35, FrameEffect, 1, 3},
    {35, FrameFootstep, 9, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type46StrafeNegative[] = {
    {28, FrameEffect, 1, 2}, {28, FrameFootstep, 2, 0}, {30, FrameFootstep, 9, 0},
    {32, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type46Strike8[] = {
    {21, FrameVisibility, 1, 1}, {22, FrameRandomSound, 1, 0}, {22, FrameVoice, 15, 0},
    {22, FrameDamage, 6, 6}, {22, FrameBeginAttack, 0x100000, 0x10000},
    {30, FrameEndAttack, 0, 0}, {30, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type46Strike9[] = {
    {28, FrameVisibility, 1, 1}, {28, FrameRandomSound, 2, 0}, {28, FrameVoice, 16, 0},
    {28, FrameDamage, 7, 7}, {28, FrameBeginAttack, 0x100000, 0x10000},
    {34, FrameEndAttack, 0, 0}, {34, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type46Strike10[] = {
    {40, FrameVisibility, 1, 1}, {40, FrameRandomSound, 2, 0}, {40, FrameVoice, 17, 0},
    {40, FrameDamage, 10, 10}, {40, FrameBeginAttack, 0x100001, 0x10000},
    {52, FrameEndAttack, 0, 0}, {52, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type46Strike7[] = {
    {25, FrameEffect, 1, 3}, {25, FrameFootstep, 2, 0}, {28, FrameVoice, 17, 0},
    {28, FrameVisibility, 1, 1}, {32, FrameDamage, 15, 15}, {36, FrameBeginAttack, 3, 0x10000},
    {38, FrameRandomSound, 2, 0}, {42, FrameEffect, 1, 2}, {42, FrameFootstep, 2, 0},
    {59, FrameEndAttack, 0, 0}, {64, FrameVisibility, 1, 0}, {86, FrameEffect, 1, 3},
    {86, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type47Walk[] = {
    {5, FrameEffect, 1, 2}, {5, FrameFootstep, 2, 0}, {47, FrameEffect, 1, 3},
    {47, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type47Run[] = {
    {22, FrameEffect, 1, 3}, {22, FrameFootstep, 4, 0}, {35, FrameEffect, 1, 2},
    {35, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type47Forward[] = {
    {27, FrameEffect, 1, 3}, {27, FrameFootstep, 4, 0}, {47, FrameEffect, 1, 2},
    {47, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type47Back[] = {
    {22, FrameEffect, 1, 2}, {22, FrameFootstep, 4, 0}, {38, FrameEffect, 1, 3},
    {38, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type47StrafePositive[] = {
    {25, FrameEffect, 1, 3}, {25, FrameFootstep, 4, 0}, {55, FrameEffect, 1, 2},
    {55, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type47StrafeNegative[] = {
    {20, FrameEffect, 1, 2}, {20, FrameFootstep, 4, 0}, {55, FrameEffect, 1, 3},
    {55, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type47Strike8[] = {
    {32, FrameRandomSound, 1, 0}, {36, FrameDamage, 10, 10},
    {36, FrameBeginAttack, 0, 0x10000}, {53, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type48Strike8[] = {
    {2, FrameVisibility, 1, 1}, {10, FrameRandomSound, 4, 0}, {22, FrameDamage, 7, 7},
    {22, FrameBeginAttack, 1, 0x10000}, {35, FrameEndAttack, 0, 0},
    {35, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em00Type46Footsteps17[] = {
    {2, FrameEffect, 1, 3}, {2, FrameFootstep, 4, 0}, {22, FrameEffect, 1, 2},
    {22, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs09Type35Walk[] = {
    {43, FrameEffect, 1, 2}, {43, FrameFootstep, 2, 0}, {85, FrameEffect, 1, 3},
    {85, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs09Type35Run[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs09Type35Back[] = {
    {30, FrameEffect, 1, 3}, {30, FrameFootstep, 2, 0}, {57, FrameEffect, 1, 2},
    {57, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs09Type35StrafePositive[] = {
    {28, FrameEffect, 1, 3}, {28, FrameFootstep, 2, 0}, {55, FrameEffect, 1, 2},
    {55, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs09Type35StrafeNegative[] = {
    {26, FrameEffect, 1, 2}, {26, FrameFootstep, 4, 0}, {55, FrameEffect, 1, 3},
    {55, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs09Type35Strike8[] = {
    {10, FrameVoice, 15, 0}, {10, FrameRandomSound, 1, 0}, {11, FrameVisibility, 1, 1},
    {11, FrameEffect, 1, 3}, {11, FrameFootstep, 4, 0}, {12, FrameDamage, 6, 6},
    {12, FrameBeginAttack, 0x100000, 0x10000}, {13, FrameEffect, 1, 2},
    {16, FrameEndAttack, 0, 0}, {16, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs09Type35Strike9[] = {
    {10, FrameRandomSound, 2, 1}, {16, FrameDamage, 4, 4},
    {16, FrameBeginAttack, 0x100000, 0x10000}, {16, FrameVoice, 15, 0},
    {18, FrameEffect, 1, 3}, {18, FrameFootstep, 4, 0}, {19, FrameVisibility, 1, 1},
    {21, FrameEndAttack, 0, 0}, {27, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs09Type35Strike10[] = {
    {25, FrameVisibility, 1, 1}, {25, FrameDamage, 8, 8}, {26, FrameBeginAttack, 1, 0x10000},
    {32, FrameEndAttack, 0, 0}, {32, FrameRandomSound, 2, 0}, {32, FrameEffect, 1, 3},
    {32, FrameFootstep, 4, 0}, {33, FrameEffect, 1, 2}, {40, FrameVoice, 15, 0},
    {42, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs09Type35Strike16[] = {
    {8, FrameVoice, 17, 0}, {10, FrameRandomSound, 1, 0}, {12, FrameDamage, 12, 12},
    {12, FrameBeginAttack, 9, 0x10000}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs09Type35Strike7[] = {
    {1, FrameVisibility, 1, 1}, {18, FrameEffect, 2, 3}, {18, FrameFootstep, 2, 0},
    {20, FrameEffect, 2, 2}, {23, FrameDamage, 10, 10}, {23, FrameBeginAttack, 1, 0x10000},
    {32, FrameRandomSound, 1, 0}, {34, FrameEffect, 2, 3}, {50, FrameEndAttack, 0, 0},
    {50, FrameEffect, 2, 2}, {50, FrameFootstep, 2, 0}, {60, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em02Type53Strike8[] = {
    {24, FrameVisibility, 1, 1}, {24, FrameRandomSound, 1, 0}, {24, FrameVoice, 15, 0},
    {24, FrameDamage, 4, 4}, {24, FrameBeginAttack, 0, 0x10000}, {39, FrameEndAttack, 0, 0},
    {39, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em02Type53Strike9[] = {
    {10, FrameVisibility, 1, 1}, {10, FrameRandomSound, 1, 0}, {10, FrameVoice, 15, 0},
    {10, FrameDamage, 6, 6}, {10, FrameBeginAttack, 1, 0x10000}, {16, FrameEndAttack, 0, 0},
    {16, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em02Type53Strike10[] = {
    {36, FrameVisibility, 1, 1}, {36, FrameVoice, 16, 0}, {36, FrameSound, 57, 0},
    {36, FrameDamage, 12, 12}, {36, FrameBeginAttack, 2, 0x10000}, {55, FrameEndAttack, 0, 0},
    {55, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs09Type35Footsteps17[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em02Type53Strike16[] = {
    {8, FrameVoice, 17, 0}, {10, FrameRandomSound, 1, 0}, {12, FrameDamage, 14, 14},
    {12, FrameBeginAttack, 9, 0x10000}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em02Type53Strike7[] = {
    {1, FrameVisibility, 1, 1}, {18, FrameEffect, 2, 3}, {18, FrameFootstep, 2, 0},
    {20, FrameEffect, 2, 2}, {21, FrameDamage, 12, 12}, {21, FrameBeginAttack, 2, 0x10000},
    {32, FrameRandomSound, 1, 0}, {34, FrameEffect, 2, 3}, {39, FrameEndAttack, 0, 0},
    {50, FrameEffect, 2, 2}, {50, FrameFootstep, 2, 0}, {60, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em03Type54Strike8[] = {
    {5, FrameEffect, 1, 2}, {5, FrameFootstep, 4, 0}, {7, FrameEffect, 1, 3},
    {7, FrameVisibility, 1, 1}, {9, FrameRandomSound, 1, 0}, {12, FrameDamage, 6, 6},
    {12, FrameBeginAttack, 0x100000, 0x90000}, {16, FrameEndAttack, 0, 0},
    {17, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em03Type54Strike9[] = {
    {2, FrameVisibility, 1, 1}, {4, FrameDamage, 4, 4},
    {4, FrameBeginAttack, 0x100000, 0x10000}, {5, FrameEffect, 1, 2},
    {8, FrameRandomSound, 1, 0}, {11, FrameEndAttack, 0, 0}, {22, FrameEffect, 1, 3},
    {22, FrameFootstep, 4, 0}, {36, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em03Type54Strike10[] = {
    {10, FrameVisibility, 1, 1}, {10, FrameDamage, 6, 6},
    {10, FrameBeginAttack, 0x100001, 0x10000}, {11, FrameRandomSound, 1, 0},
    {18, FrameEndAttack, 0, 0}, {19, FrameVisibility, 1, 0}, {20, FrameEffect, 1, 3},
    {20, FrameFootstep, 4, 0}, {23, FrameEffect, 1, 2}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em03Type54Strike11[] = {
    {15, FrameVisibility, 1, 1}, {15, FrameDamage, 7, 7}, {15, FrameBeginAttack, 1, 0x90000},
    {15, FrameDamage, 7, 7}, {23, FrameRandomSound, 1, 1}, {26, FrameEndAttack, 0, 0},
    {26, FrameVisibility, 1, 0}, {30, FrameEffect, 4, 1}, {30, FrameFootstep, 6, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em03Type54Strike7[] = {
    {17, FrameEffect, 2, 3}, {17, FrameFootstep, 4, 0}, {18, FrameVisibility, 1, 1},
    {21, FrameDamage, 8, 8}, {21, FrameBeginAttack, 2, 0x10000}, {25, FrameRandomSound, 1, 1},
    {26, FrameEffect, 2, 2}, {26, FrameFootstep, 4, 0}, {38, FrameEffect, 2, 3},
    {38, FrameFootstep, 4, 0}, {40, FrameEndAttack, 0, 0}, {48, FrameVisibility, 1, 0},
    {50, FrameEffect, 2, 2}, {50, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type55Walk[] = {
    {43, FrameEffect, 1, 2}, {43, FrameFootstep, 2, 0}, {85, FrameEffect, 1, 3},
    {85, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type55Run[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type55Back[] = {
    {30, FrameEffect, 1, 3}, {30, FrameFootstep, 2, 0}, {57, FrameEffect, 1, 2},
    {57, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type55StrafePositive[] = {
    {28, FrameEffect, 1, 3}, {28, FrameFootstep, 2, 0}, {55, FrameEffect, 1, 2},
    {55, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type55StrafeNegative[] = {
    {26, FrameEffect, 1, 2}, {26, FrameFootstep, 4, 0}, {55, FrameEffect, 1, 3},
    {55, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type55Strike8[] = {
    {10, FrameVoice, 15, 0}, {10, FrameRandomSound, 1, 0}, {11, FrameVisibility, 1, 1},
    {11, FrameEffect, 1, 3}, {11, FrameFootstep, 4, 0}, {12, FrameDamage, 9, 9},
    {12, FrameBeginAttack, 0x100000, 0x10000}, {13, FrameEffect, 1, 2},
    {16, FrameEndAttack, 0, 0}, {16, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type55Strike9[] = {
    {10, FrameRandomSound, 2, 1}, {16, FrameDamage, 6, 6},
    {16, FrameBeginAttack, 0x100000, 0x10000}, {16, FrameVoice, 15, 0},
    {18, FrameEffect, 1, 3}, {18, FrameFootstep, 4, 0}, {21, FrameVisibility, 1, 1},
    {21, FrameEndAttack, 0, 0}, {27, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type55Strike10[] = {
    {25, FrameVisibility, 1, 1}, {25, FrameDamage, 12, 12}, {25, FrameBeginAttack, 1, 0x10000},
    {32, FrameEndAttack, 0, 0}, {32, FrameRandomSound, 2, 0}, {32, FrameEffect, 1, 3},
    {32, FrameFootstep, 4, 0}, {33, FrameEffect, 1, 2}, {40, FrameVoice, 15, 0},
    {42, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type55Strike14[] = {
    {1, FrameDamage, 5, 5}, {1, FrameBeginAttack, 0x280, 0x70000}, {22, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type55Grab15[] = {
    {1, FrameSound, 67, 0}, {2, FrameSound, 0x3ec, 0}, {28, FrameSound, 67, 0},
    {67, FrameSound, 42, 0}, {94, FrameSound, 4, 0}, {94, FrameSound, 0x3eb, 0},
    {94, FrameParamCallback, (unsigned)(unsigned long)em04CaptureHit, 100},
    {187, FrameSound, 29, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type55Strike16[] = {
    {8, FrameVoice, 17, 0}, {10, FrameRandomSound, 1, 0}, {12, FrameDamage, 14, 14},
    {12, FrameBeginAttack, 9, 0x10000}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type55Strike7[] = {
    {1, FrameVisibility, 1, 1}, {18, FrameEffect, 2, 3}, {18, FrameFootstep, 2, 0},
    {20, FrameEffect, 2, 2}, {23, FrameDamage, 10, 10}, {23, FrameBeginAttack, 2, 0x10000},
    {32, FrameRandomSound, 1, 0}, {34, FrameEffect, 2, 3}, {50, FrameEndAttack, 0, 0},
    {50, FrameEffect, 2, 2}, {50, FrameFootstep, 2, 0}, {60, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type56Strike8[] = {
    {22, FrameVisibility, 1, 1}, {22, FrameRandomSound, 1, 0}, {22, FrameVoice, 15, 0},
    {24, FrameDamage, 6, 6}, {24, FrameBeginAttack, 0, 0x10000}, {39, FrameEndAttack, 0, 0},
    {39, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type56Strike9[] = {
    {10, FrameVisibility, 1, 1}, {10, FrameRandomSound, 1, 0}, {10, FrameVoice, 15, 0},
    {10, FrameDamage, 8, 8}, {10, FrameBeginAttack, 0, 0x10000}, {23, FrameEndAttack, 0, 0},
    {23, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type56Strike10[] = {
    {36, FrameVisibility, 1, 1}, {36, FrameVoice, 16, 0}, {36, FrameSound, 57, 0},
    {36, FrameDamage, 14, 14}, {36, FrameBeginAttack, 2, 0x10000}, {55, FrameEndAttack, 0, 0},
    {55, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type55Footsteps17[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type56Strike16[] = {
    {8, FrameVoice, 17, 0}, {10, FrameRandomSound, 1, 0}, {12, FrameDamage, 16, 16},
    {12, FrameBeginAttack, 9, 0x10000}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em04Type56Strike7[] = {
    {1, FrameVisibility, 1, 1}, {18, FrameEffect, 2, 3}, {18, FrameFootstep, 2, 0},
    {20, FrameEffect, 2, 2}, {23, FrameDamage, 10, 10}, {23, FrameBeginAttack, 2, 0x10000},
    {32, FrameRandomSound, 1, 0}, {34, FrameEffect, 2, 3}, {50, FrameEndAttack, 0, 0},
    {50, FrameEffect, 2, 2}, {50, FrameFootstep, 2, 0}, {60, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em05Type57Strike7[] = {
    {42, FrameVisibility, 1, 1}, {48, FrameDamage, 10, 10}, {48, FrameBeginAttack, 2, 0x10000},
    {48, FrameRandomSound, 1, 0}, {60, FrameVisibility, 1, 0}, {60, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em05Type57Strike11[] = {
    {28, FrameDamage, 10, 10}, {28, FrameBeginAttack, 0, 0x10000}, {29, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em06Type60Walk[] = {
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em08Type62Walk[] = {
    {43, FrameEffect, 1, 2}, {43, FrameFootstep, 2, 0}, {85, FrameEffect, 1, 3},
    {85, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em08Type62Run[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em08Type62Back[] = {
    {30, FrameEffect, 1, 3}, {30, FrameFootstep, 2, 0}, {57, FrameEffect, 1, 2},
    {57, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em08Type62StrafePositive[] = {
    {28, FrameEffect, 1, 3}, {28, FrameFootstep, 2, 0}, {55, FrameEffect, 1, 2},
    {55, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em08Type62StrafeNegative[] = {
    {26, FrameEffect, 1, 2}, {26, FrameFootstep, 4, 0}, {55, FrameEffect, 1, 3},
    {55, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em08Type62Footsteps17[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em08Type62Strike7[] = {
    {13, FrameVisibility, 1, 1}, {13, FrameRandomSound, 1, 0}, {13, FrameDamage, 15, 15},
    {13, FrameBeginAttack, 2, 0x10000}, {30, FrameEndAttack, 0, 0},
    {30, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em08Type62Strike8[] = {
    {9, FrameVisibility, 1, 1}, {9, FrameRandomSound, 1, 0}, {9, FrameVoice, 15, 0},
    {9, FrameDamage, 6, 6}, {9, FrameBeginAttack, 0, 0x10000}, {20, FrameEndAttack, 0, 0},
    {20, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em08Type62Strike9[] = {
    {0, FrameVisibility, 1, 1}, {0, FrameRandomSound, 1, 0}, {0, FrameVoice, 15, 0},
    {0, FrameDamage, 6, 6}, {0, FrameBeginAttack, 0, 0x10000}, {7, FrameEndAttack, 0, 0},
    {7, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em08Type62List10[] = {
    {75, FrameRandomSound, 1, 0}, {75, FrameVisibility, 1, 1},
    {75, FrameSubjectVibrate, 100, 30}, {85, FrameVisibility, 1, 0},
    {103, FrameRandomSound, 1, 0}, {103, FrameVisibility, 1, 1},
    {108, FrameSubjectVibrate, 100, 30}, {113, FrameVisibility, 1, 0},
    {115, FrameRandomSound, 1, 0}, {115, FrameVisibility, 1, 1},
    {120, FrameSubjectVibrate, 100, 30}, {125, FrameVisibility, 1, 0},
    {154, FrameUnpair, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em08Type62Sounds11[] = {
    {10, FrameSound, 0xc83, 0}, {23, FrameSound, 0xc83, 0}, {32, FrameSound, 0xc83, 0},
    {43, FrameSound, 0xc83, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em09Type63Walk[] = {
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em09Type63Run[] = {
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em09Type63Back[] = {
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em09Type63StrafePositive[] = {
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em09Type63StrafeNegative[] = {
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em09Type63Empty17[] = {
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em09Type63Empty8[] = {
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em10Type64Strike7[] = {
    {29, FrameVoice, 15, 0}, {29, FrameSound, 63, 0}, {29, FrameDamage, 10, 10},
    {29, FrameBeginAttack, 0x20000, 0x40000}, {35, FrameEndAttack, 0, 0},
    {43, FrameVoice, 15, 0}, {43, FrameSound, 63, 0}, {43, FrameDamage, 10, 10},
    {43, FrameBeginAttack, 0x20000, 0xc0000}, {49, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em10Type64Strike8[] = {
    {10, FrameVoice, 15, 0}, {10, FrameSound, 63, 0}, {10, FrameDamage, 9, 9},
    {10, FrameBeginAttack, 0x20000, 0x20000}, {16, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em10Type64Strike9[] = {
    {12, FrameVoice, 15, 0}, {12, FrameSound, 63, 0}, {12, FrameDamage, 6, 6},
    {12, FrameBeginAttack, 0x20000, 0xa0000}, {18, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em10Type64Strike10[] = {
    {21, FrameVoice, 15, 0}, {21, FrameSound, 63, 0}, {21, FrameDamage, 12, 12},
    {21, FrameBeginAttack, 0x11001, 0xc0000}, {29, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em10Type64Strike11[] = {
    {14, FrameVoice, 15, 0}, {14, FrameSound, 63, 0}, {14, FrameDamage, 5, 5},
    {14, FrameBeginAttack, 0x10001, 0x40000}, {19, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em10Type64Strike12[] = {
    {19, FrameVoice, 15, 0}, {19, FrameSound, 63, 0}, {19, FrameDamage, 10, 10},
    {19, FrameBeginAttack, 0x10001, 0x40000}, {27, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em10Type64Strike13[] = {
    {2, FrameVoice, 15, 0}, {2, FrameSound, 63, 0}, {2, FrameDamage, 5, 5},
    {2, FrameBeginAttack, 0x10000, 0xc0000}, {6, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em10Type64Empty16[] = {
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc07Type10Walk[] = {
    {1, FrameEffect, 1, 4}, {1, FrameFootstep, 2, 0}, {21, FrameEffect, 1, 3},
    {21, FrameFootstep, 2, 0}, {37, FrameEffect, 1, 6}, {37, FrameFootstep, 2, 0},
    {56, FrameEffect, 1, 2}, {56, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc07Type10Run[] = {
    {10, FrameEffect, 1, 4}, {10, FrameFootstep, 4, 0}, {14, FrameEffect, 1, 6},
    {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3}, {27, FrameFootstep, 4, 0},
    {31, FrameEffect, 1, 2}, {31, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc07Type10StrafePositive[] = {
    {8, FrameEffect, 1, 6}, {8, FrameFootstep, 4, 0}, {25, FrameEffect, 1, 3},
    {25, FrameFootstep, 4, 0}, {45, FrameEffect, 1, 4}, {45, FrameFootstep, 4, 0},
    {58, FrameEffect, 1, 2}, {58, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc07Type10StrafeNegative[] = {
    {8, FrameEffect, 1, 4}, {8, FrameFootstep, 4, 0}, {25, FrameEffect, 1, 3},
    {25, FrameFootstep, 4, 0}, {59, FrameEffect, 1, 2}, {59, FrameFootstep, 4, 0},
    {83, FrameEffect, 1, 6}, {83, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc07Type10Grab8[] = {
    {1, FrameSound, 0xc14, 0}, {2, FrameSound, 67, 0},
    {29, FrameCallback, (unsigned)(unsigned long)em12GrabHit, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc07Type10Grab9[] = {
    {1, FrameSound, 0xc15, 0}, {58, FrameCallback, (unsigned)(unsigned long)em12GrabHit, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc07Type10Voice10[] = {
    {29, FrameEffect, 6, 4}, {30, FrameVoice, 9, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc07Type10Voice11[] = {
    {58, FrameEffect, 6, 4}, {59, FrameVoice, 9, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc07Type10Footsteps12[] = {
    {20, FrameSound, 33, 0}, {45, FrameFootstep, 7, 0}, {45, FrameEffect, 4, 1},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em28Type71Strike8[] = {
    {5, FrameEffect, 1, 2}, {5, FrameFootstep, 4, 0}, {7, FrameEffect, 1, 3},
    {7, FrameVisibility, 1, 1}, {9, FrameRandomSound, 1, 0}, {12, FrameDamage, 6, 6},
    {12, FrameBeginAttack, 0x100000, 0x90000}, {15, FrameVoice, 15, 0},
    {16, FrameEndAttack, 0, 0}, {17, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em28Type71Strike9[] = {
    {2, FrameVisibility, 1, 1}, {4, FrameDamage, 6, 6},
    {4, FrameBeginAttack, 0x100000, 0x10000}, {5, FrameEffect, 1, 2},
    {8, FrameRandomSound, 1, 0}, {11, FrameEndAttack, 0, 0}, {15, FrameVoice, 16, 0},
    {22, FrameEffect, 1, 3}, {22, FrameFootstep, 4, 0}, {36, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em28Type71Strike12[] = {
    {21, FrameVisibility, 1, 1}, {21, FrameDamage, 10, 10}, {21, FrameBeginAttack, 1, 0x10000},
    {22, FrameEffect, 1, 3}, {23, FrameVoice, 17, 0}, {25, FrameEndAttack, 0, 0},
    {25, FrameEffect, 1, 2}, {28, FrameVisibility, 1, 0}, {47, FrameEffect, 4, 1},
    {70, FrameEffect, 4, 1}, {70, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em28Type71Strike10[] = {
    {10, FrameVisibility, 1, 1}, {10, FrameDamage, 8, 8},
    {10, FrameBeginAttack, 0x100001, 0x10000}, {11, FrameRandomSound, 1, 0},
    {18, FrameEndAttack, 0, 0}, {19, FrameVisibility, 1, 0}, {20, FrameEffect, 1, 3},
    {20, FrameFootstep, 4, 0}, {21, FrameVoice, 15, 0}, {23, FrameEffect, 1, 2},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em28Type71Strike11[] = {
    {15, FrameVisibility, 1, 1}, {15, FrameDamage, 7, 7}, {15, FrameBeginAttack, 1, 0x90000},
    {15, FrameDamage, 7, 7}, {21, FrameVoice, 17, 0}, {23, FrameRandomSound, 1, 1},
    {26, FrameEndAttack, 0, 0}, {26, FrameVisibility, 1, 0}, {30, FrameEffect, 4, 1},
    {30, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em28Type71Strike7[] = {
    {17, FrameEffect, 2, 3}, {17, FrameFootstep, 4, 0}, {18, FrameVisibility, 1, 1},
    {21, FrameDamage, 10, 10}, {21, FrameBeginAttack, 2, 0x10000}, {23, FrameVoice, 17, 0},
    {25, FrameRandomSound, 1, 1}, {26, FrameEffect, 2, 2}, {26, FrameFootstep, 4, 0},
    {38, FrameEffect, 2, 3}, {38, FrameFootstep, 4, 0}, {40, FrameEndAttack, 0, 0},
    {48, FrameVisibility, 1, 0}, {50, FrameEffect, 2, 2}, {50, FrameFootstep, 4, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em18Type73Walk[] = {
    {40, FrameEffect, 1, 2}, {40, FrameSound, 0xc7f, 0}, {84, FrameEffect, 1, 3},
    {84, FrameSound, 0xc7f, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em18Type73Run[] = {
    {11, FrameEffect, 1, 2}, {11, FrameSound, 0xc7f, 0}, {32, FrameEffect, 1, 3},
    {32, FrameSound, 0xc7f, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em18Type73Forward[] = {
    {16, FrameEffect, 1, 2}, {16, FrameSound, 0xc7f, 0}, {48, FrameEffect, 1, 3},
    {48, FrameSound, 0xc7f, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em18Type73Back[] = {
    {16, FrameEffect, 1, 2}, {16, FrameSound, 0xc7f, 0}, {49, FrameEffect, 1, 3},
    {49, FrameSound, 0xc7f, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em18Type73StrafePositive[] = {
    {16, FrameEffect, 1, 2}, {16, FrameSound, 0xc7f, 0}, {48, FrameEffect, 1, 3},
    {48, FrameSound, 0xc7f, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em18Type73StrafeNegative[] = {
    {16, FrameEffect, 1, 2}, {16, FrameSound, 0xc7f, 0}, {49, FrameEffect, 1, 3},
    {49, FrameSound, 0xc7f, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em18Type73Effects17[] = {
    {13, FrameEffect, 1, 2}, {13, FrameSound, 0xc7f, 0}, {29, FrameEffect, 1, 3},
    {29, FrameSound, 0xc7f, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em24Type81Strike8[] = {
    {21, FrameVisibility, 1, 1}, {23, FrameRandomSound, 1, 0}, {23, FrameVoice, 15, 0},
    {24, FrameDamage, 10, 10}, {24, FrameBeginAttack, 0x910000, 0x10000},
    {28, FrameEndAttack, 0, 0}, {28, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em24Type81Strike9[] = {
    {30, FrameRandomSound, 2, 0}, {31, FrameVoice, 16, 0}, {31, FrameDamage, 10, 10},
    {31, FrameBeginAttack, 0x910000, 0x10000}, {38, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em24Type81Strike10[] = {
    {32, FrameRandomSound, 2, 0}, {40, FrameVoice, 17, 0}, {44, FrameDamage, 15, 15},
    {44, FrameBeginAttack, 0x910001, 0x10000}, {61, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em24Type81Strike7[] = {
    {25, FrameEffect, 1, 3}, {25, FrameFootstep, 2, 0}, {28, FrameVoice, 17, 0},
    {28, FrameVisibility, 1, 1}, {32, FrameDamage, 15, 15},
    {36, FrameBeginAttack, 0x810002, 0x10000}, {38, FrameRandomSound, 2, 0},
    {42, FrameEffect, 1, 2}, {42, FrameFootstep, 2, 0}, {59, FrameEndAttack, 0, 0},
    {64, FrameVisibility, 1, 0}, {86, FrameEffect, 1, 3}, {86, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em29Type108Strike8[] = {
    {16, FrameVisibility, 1, 1}, {16, FrameRandomSound, 1, 0}, {16, FrameVoice, 15, 0},
    {21, FrameDamage, 8, 8}, {21, FrameBeginAttack, 0x100000, 0x10000},
    {26, FrameEndAttack, 0, 0}, {35, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em29Type108Strike9[] = {
    {19, FrameVisibility, 1, 1}, {19, FrameRandomSound, 1, 0}, {19, FrameVoice, 15, 0},
    {22, FrameDamage, 8, 8}, {22, FrameBeginAttack, 0x100000, 0x10000},
    {26, FrameEndAttack, 0, 0}, {33, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em29Type108Strike10[] = {
    {27, FrameVisibility, 1, 1}, {27, FrameRandomSound, 1, 0}, {27, FrameVoice, 15, 0},
    {31, FrameDamage, 8, 8}, {31, FrameBeginAttack, 0x100000, 0x10000},
    {36, FrameEndAttack, 0, 0}, {40, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em29Type108Strike7[] = {
    {22, FrameVisibility, 1, 1}, {22, FrameRandomSound, 1, 0}, {22, FrameVoice, 15, 0},
    {24, FrameDamage, 12, 12}, {24, FrameBeginAttack, 0x100002, 0x10000},
    {45, FrameEndAttack, 0, 0}, {49, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em30Type111Strike8[] = {
    {16, FrameVisibility, 1, 1}, {16, FrameRandomSound, 1, 0}, {16, FrameVoice, 15, 0},
    {17, FrameDamage, 8, 8}, {17, FrameBeginAttack, 0x100000, 0x10000},
    {21, FrameEndAttack, 0, 0}, {27, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em30Type111Strike9[] = {
    {12, FrameVisibility, 1, 1}, {12, FrameRandomSound, 1, 0}, {12, FrameVoice, 15, 0},
    {19, FrameDamage, 6, 6}, {19, FrameBeginAttack, 0x100000, 0x10000},
    {24, FrameEndAttack, 0, 0}, {26, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em30Type111Strike10[] = {
    {14, FrameVisibility, 1, 1}, {14, FrameRandomSound, 1, 0}, {14, FrameVoice, 15, 0},
    {15, FrameDamage, 10, 10}, {15, FrameBeginAttack, 0x100000, 0x10000},
    {19, FrameEndAttack, 0, 0}, {20, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent em30Type111Strike7[] = {
    {18, FrameVisibility, 1, 1}, {18, FrameRandomSound, 1, 0}, {18, FrameVoice, 15, 0},
    {19, FrameDamage, 14, 14}, {19, FrameBeginAttack, 0x100002, 0x10000},
    {23, FrameEndAttack, 0, 0}, {33, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc00Type3Walk[] = {
    {1, FrameEffect, 1, 3}, {1, FrameFootstep, 2, 0}, {28, FrameEffect, 1, 2},
    {28, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc00Type3Forward[] = {
    {23, FrameEffect, 1, 3}, {23, FrameFootstep, 2, 0}, {51, FrameEffect, 1, 2},
    {51, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc00Type3Run[] = {
    {1, FrameEffect, 1, 3}, {1, FrameFootstep, 4, 0}, {15, FrameEffect, 1, 2},
    {15, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc00Type3ExtraSteps[] = {
    {18, FrameEffect, 1, 3}, {18, FrameFootstep, 2, 0}, {34, FrameEffect, 1, 2},
    {34, FrameFootstep, 2, 0}, {51, FrameEffect, 1, 3}, {51, FrameFootstep, 2, 0},
    {63, FrameEffect, 1, 2}, {63, FrameFootstep, 2, 0}, {87, FrameEffect, 1, 3},
    {87, FrameFootstep, 2, 0}, {107, FrameEffect, 1, 2}, {107, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc00Type3Back[] = {
    {18, FrameEffect, 1, 3}, {18, FrameFootstep, 2, 0}, {36, FrameEffect, 1, 2},
    {36, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc01Type4Walk[] = {
    {1, FrameEffect, 1, 3}, {1, FrameFootstep, 2, 0}, {28, FrameEffect, 1, 2},
    {28, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc01Type4Forward[] = {
    {23, FrameEffect, 1, 3}, {23, FrameFootstep, 2, 0}, {51, FrameEffect, 1, 2},
    {51, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc01Type4Run[] = {
    {1, FrameEffect, 1, 3}, {1, FrameFootstep, 4, 0}, {15, FrameEffect, 1, 2},
    {15, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc01Type4ExtraSteps[] = {
    {18, FrameEffect, 1, 3}, {18, FrameFootstep, 2, 0}, {34, FrameEffect, 1, 2},
    {34, FrameFootstep, 2, 0}, {51, FrameEffect, 1, 3}, {51, FrameFootstep, 2, 0},
    {63, FrameEffect, 1, 2}, {63, FrameFootstep, 2, 0}, {87, FrameEffect, 1, 3},
    {87, FrameFootstep, 2, 0}, {107, FrameEffect, 1, 2}, {107, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc01Type4Back[] = {
    {18, FrameEffect, 1, 3}, {18, FrameFootstep, 2, 0}, {36, FrameEffect, 1, 2},
    {36, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc06Type9Walk[] = {
    {1, FrameEffect, 1, 3}, {1, FrameFootstep, 2, 0}, {31, FrameEffect, 1, 2},
    {31, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc06Type9Forward[] = {
    {1, FrameEffect, 1, 3}, {1, FrameFootstep, 2, 0}, {39, FrameEffect, 1, 2},
    {39, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc06Type9Run[] = {
    {1, FrameEffect, 1, 3}, {1, FrameFootstep, 4, 0}, {19, FrameEffect, 1, 2},
    {19, FrameFootstep, 4, 0}, {38, FrameEffect, 1, 3}, {38, FrameFootstep, 4, 0},
    {56, FrameEffect, 1, 2}, {56, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc06Type9ExtraSteps[] = {
    {8, FrameEffect, 1, 3}, {8, FrameFootstep, 2, 0}, {21, FrameEffect, 1, 2},
    {21, FrameFootstep, 2, 0}, {39, FrameEffect, 1, 3}, {39, FrameFootstep, 2, 0},
    {63, FrameEffect, 1, 2}, {63, FrameFootstep, 2, 0}, {92, FrameEffect, 1, 3},
    {92, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent npc06Type9Back[] = {
    {27, FrameEffect, 1, 3}, {27, FrameFootstep, 2, 0}, {42, FrameEffect, 1, 2},
    {42, FrameFootstep, 2, 0}, {53, FrameEffect, 1, 3}, {53, FrameFootstep, 2, 0},
    {77, FrameEffect, 1, 2}, {77, FrameFootstep, 2, 0}, {83, FrameEffect, 1, 3},
    {83, FrameFootstep, 2, 0}, {116, FrameEffect, 1, 2}, {116, FrameFootstep, 2, 0},
    {132, FrameEffect, 1, 3}, {132, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent rikimaruRunCues[] = {
    {7, FrameFootstep, 4, 0}, {7, FrameEffect, 1, 2}, {22, FrameFootstep, 4, 0},
    {22, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent rikimaruWalk[] = {
    {14, FrameFootstep, 2, 0}, {14, FrameEffect, 1, 2}, {43, FrameFootstep, 2, 0},
    {43, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent rikimaruStrafeNegative[] = {
    {19, FrameFootstep, 2, 0}, {19, FrameEffect, 1, 3}, {37, FrameFootstep, 2, 0},
    {37, FrameEffect, 1, 2}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent rikimaruStrafePositive[] = {
    {16, FrameFootstep, 2, 0}, {16, FrameEffect, 1, 2}, {40, FrameFootstep, 2, 0},
    {40, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent rikimaruBack[] = {
    {16, FrameEffect, 1, 3}, {16, FrameFootstep, 2, 0}, {40, FrameEffect, 1, 2},
    {40, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent rikimaruStrike13[] = {
    {12, FrameVisibility, 1, 1}, {12, FrameDamage, 7, 7}, {12, FrameBeginAttack, 1, 0x10000},
    {14, FrameRandomSound, 2, 0}, {19, FrameEffect, 1, 2}, {19, FrameFootstep, 2, 0},
    {20, FrameVoice, 17, 0}, {21, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent rikimaruStrike14[] = {
    {20, FrameVisibility, 1, 1}, {20, FrameDamage, 15, 15}, {20, FrameBeginAttack, 5, 0x10000},
    {22, FrameRandomSound, 2, 0}, {22, FrameEffect, 1, 2}, {22, FrameFootstep, 2, 0},
    {28, FrameEffect, 1, 2}, {30, FrameVoice, 17, 0}, {34, FrameEffect, 1, 3},
    {42, FrameEndAttack, 0, 0}, {42, FrameVisibility, 1, 0}, {65, FrameEffect, 1, 2},
    {65, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameRun[] = {
    {0, FrameEffect, 1, 2}, {0, FrameFootstep, 4, 0}, {13, FrameEffect, 1, 3},
    {13, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameWalk[] = {
    {10, FrameEffect, 1, 2}, {10, FrameFootstep, 2, 0}, {39, FrameEffect, 1, 3},
    {39, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameStrafeNegative[] = {
    {11, FrameEffect, 1, 3}, {11, FrameFootstep, 2, 0}, {40, FrameEffect, 1, 2},
    {40, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameStrafePositive[] = {
    {9, FrameEffect, 1, 2}, {9, FrameFootstep, 2, 0}, {39, FrameEffect, 1, 3},
    {39, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameBack[] = {
    {15, FrameEffect, 1, 3}, {15, FrameFootstep, 2, 0}, {41, FrameEffect, 1, 2},
    {41, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameStrike7[] = {
    {17, FrameEffect, 2, 3}, {17, FrameFootstep, 2, 0}, {18, FrameVisibility, 1, 1},
    {21, FrameDamage, 7, 7}, {21, FrameBeginAttack, 2, 0x10000}, {23, FrameVoice, 17, 0},
    {25, FrameRandomSound, 1, 1}, {26, FrameEffect, 2, 2}, {26, FrameFootstep, 2, 0},
    {38, FrameEffect, 2, 3}, {38, FrameFootstep, 4, 0}, {40, FrameEndAttack, 0, 0},
    {48, FrameVisibility, 1, 0}, {50, FrameEffect, 2, 2}, {50, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent tesshuStrike7[] = {
    {2, FrameSound, 67, 0}, {16, FrameDamage, 20, 20},
    {16, FrameBeginAttack, 0xc0001, 0x30000}, {22, FrameSound, 65, 0},
    {26, FrameDamage, 10, 10}, {26, FrameBeginAttack, 0x21000, 0x30000},
    {32, FrameSound, 16, 0}, {32, FrameVoice, 17, 0}, {46, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent tesshuRun[] = {
    {5, FrameFootstep, 4, 0}, {8, FrameEffect, 1, 2}, {23, FrameFootstep, 4, 0},
    {26, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};

// Complete sequences adjacent to the live tables with no known directory reference.

DATA_SECTION ActorFrameEvent bs01SpareStrike[] = {
    {8, FrameVoice, 17, 0}, {10, FrameRandomSound, 1, 0}, {12, FrameDamage, 16, 16},
    {12, FrameBeginAttack, 9, 0x10000}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs10SpareStrike[] = {
    {19, FrameVisibility, 1, 1}, {19, FrameRandomSound, 4, 0}, {19, FrameDamage, 25, 25},
    {19, FrameBeginAttack, 1, 0x10000}, {33, FrameEndAttack, 0, 0},
    {33, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pl01SpareHit[] = {
    {19, FrameDamage, 15, 15}, {19, FrameBeginAttack, 4, 0xc0000}, {24, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs22EmptyList[] = {
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pairedFootsteps40[] = {
    {40, FrameFootstep, 7, 0}, {40, FrameEffect, 4, 1}, {66, FrameFootstep, 7, 0},
    {66, FrameEffect, 4, 1}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pairedFootsteps48[] = {
    {48, FrameFootstep, 7, 0}, {48, FrameEffect, 4, 1}, {78, FrameFootstep, 7, 0},
    {78, FrameEffect, 4, 1}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pairedFootsteps50A[] = {
    {50, FrameFootstep, 7, 0}, {50, FrameEffect, 4, 1}, {70, FrameFootstep, 7, 0},
    {70, FrameEffect, 4, 1}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent pairedFootsteps50B[] = {
    {50, FrameFootstep, 7, 0}, {55, FrameEffect, 4, 1}, {77, FrameFootstep, 7, 0},
    {77, FrameEffect, 4, 1}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent spareSteps30[] = {
    {30, FrameEffect, 1, 2}, {30, FrameFootstep, 2, 0}, {50, FrameEffect, 1, 3},
    {50, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent spareSteps26[] = {
    {26, FrameEffect, 1, 3}, {26, FrameFootstep, 2, 0}, {53, FrameEffect, 1, 2},
    {53, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent spareJumpSoundA[] = {
    {1, FrameEffect, 4, 0}, {1, FrameSound, 24, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent spareJumpSoundB[] = {
    {1, FrameEffect, 4, 0}, {1, FrameSound, 24, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent spareSteps20[] = {
    {20, FrameEffect, 1, 2}, {20, FrameFootstep, 2, 0}, {50, FrameEffect, 1, 3},
    {50, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent spareSlideEvents[] = {
    {1, FrameVisibility, 1, 1}, {1, FrameEffect, 1, 3}, {1, FrameFootstep, 2, 0},
    {9, FrameDamage, 10, 10}, {9, FrameBeginAttack, 1, 0x10000}, {11, FrameSound, 59, 0},
    {19, FrameVisibility, 1, 0}, {22, FrameEffect, 1, 2}, {22, FrameFootstep, 2, 0},
    {25, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent spareHookEffects[] = {
    {5, FrameEffect, 1, 3}, {8, FrameEffect, 1, 2}, {8, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent spareDashStepsA[] = {
    {3, FrameEffect, 1, 3}, {3, FrameFootstep, 0, 0}, {19, FrameEffect, 1, 2},
    {19, FrameFootstep, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent spareDashStepsB[] = {
    {3, FrameEffect, 1, 3}, {3, FrameFootstep, 0, 0}, {32, FrameEffect, 1, 2},
    {32, FrameFootstep, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameSpareStrikeA[] = {
    {10, FrameVisibility, 1, 1}, {12, FrameEffect, 4, 0}, {12, FrameSound, 24, 0},
    {18, FrameDamage, 7, 7}, {18, FrameBeginAttack, 0, 0x90000}, {23, FrameRandomSound, 1, 1},
    {26, FrameEndAttack, 0, 0}, {36, FrameVisibility, 1, 0}, {43, FrameEffect, 4, 1},
    {43, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameSpareStrikeB[] = {
    {12, FrameEffect, 4, 0}, {12, FrameSound, 24, 0}, {23, FrameVisibility, 1, 1},
    {32, FrameDamage, 7, 7}, {32, FrameBeginAttack, 0, 0x10000}, {33, FrameRandomSound, 1, 1},
    {40, FrameVisibility, 1, 0}, {40, FrameEffect, 4, 1}, {40, FrameFootstep, 6, 0},
    {42, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

// The first six slots cover walk, run, forward, back and both strafe directions.
// The later slots are specific to each move set. BS08 also uses slot 18 for animation 189.

// Actor types 31, 91
DATA_SECTION ActorFrameEvent *bs06Type31Events[] = {
    bs06Type31Walk, bs06Type31Run, bs06Type31Walk, bs06Type31Back, bs06Type31StrafePositive,
    bs06Type31StrafeNegative, bs06Type31Walk, bs06Type31Empty7, bs06Type31Strike8,
    bs06Type31Strike9, bs06Type31Voice10, bs06Type31Voice11, bs06Type31Strike8,
    bs06Type31Strike8, bs06Type31Strike8, bs06Type31Strike8, bs06Type31Voice16,
    bs06Type31Footsteps17
};

// Actor types 32, 44, 92
DATA_SECTION ActorFrameEvent *bs18Type32Events[] = {
    bs18Type32Walk, bs18Type32Run, bs18Type32Walk, bs18Type32Walk, bs18Type32StrafePositive,
    bs18Type32StrafeNegative, bs18Type32Walk, bs18Type32Strike7, bs18Type32Strike7,
    bs18Type32Voice9, bs18Type32Sounds10, bs18Type32Footsteps11, bs18Type32Footsteps12,
    bs18Type32Strike13, bs18Type32Strike14, bs18Type32GrabShots, bs18Type32Voice16, 0
};

// Actor type 33
DATA_SECTION ActorFrameEvent *bs08Type33Events[] = {
    em00Type46Walk, em00Type46Run, em00Type46Forward, em00Type46Back, em00Type46StrafePositive,
    em00Type46StrafeNegative, em00Type46Walk, bs10SlideEvents, em00Type46Strike8,
    em00Type46Strike9, em00Type46Strike10, bs08Type33Strike11, bs08Type33Strike12,
    bs08Type33Footsteps13, bs08Type33Strike14, em00Type46Strike7, bs08Type33Footsteps16,
    bs08Type33Footsteps17, bs08Type33Animation189
};

// Actor types 34, 93
DATA_SECTION ActorFrameEvent *bs08Type34Events[] = {
    bs13Type39Walk, bs13Type39Run, bs13Type39Forward, bs13Type39Back, bs13Type39StrafePositive,
    bs13Type39StrafeNegative, bs13Type39Walk, bs10SlideEvents, em00Type46Strike8,
    em00Type46Strike9, em00Type46Strike10, bs08Type33Strike11, bs08Type33Strike12,
    bs08Type33Footsteps13, bs08Type33Strike14, em00Type46Strike7, bs08Type33Footsteps16,
    bs08Type33Footsteps17, bs08Type33Animation189
};

// Actor types 36, 94
DATA_SECTION ActorFrameEvent *bs10Type36Events[] = {
    em00Type46Walk, em00Type46Run, em00Type46Forward, em00Type46Back, em00Type46StrafePositive,
    em00Type46StrafeNegative, em00Type46Walk, em00Type46Strike7, em00Type46Strike8,
    em00Type46Strike9, em00Type46Strike10, em00Type46Strike7, bs10Type36Sounds12,
    em00Type46Strike8, em00Type46Strike8, em00Type46Strike8, em00Type46Strike8,
    em00Type46Footsteps17
};

// Actor type 37
DATA_SECTION ActorFrameEvent *bs11Type37Events[] = {
    bs11Type37Walk, bs11Type37Run, bs11Type37Walk, bs11Type37Back, bs11Type37StrafePositive,
    bs11Type37StrafeNegative, bs11Type37Walk, bs11Type37Voice7, bs11Type37Voice7,
    bs11Type37Strike9, bs11Type37Voice10, bs11Type37Strike11, bs11Type37Strike12,
    bs11Type37Sounds13, bs11Type37GrabSounds, bs11Type37Voice7, bs11Type37GrabSounds + 10,
    bs11Type37Effects17
};

// Actor type 83
DATA_SECTION ActorFrameEvent *pl20Type83Events[] = {
    rikimaruRunCues, rikimaruRunCues, rikimaruRunCues, rikimaruBack, rikimaruRunCues, rikimaruRunCues, rikimaruRunCues,
    pl20Type83Strike7, pl20Type83Strike8, pl20Type83Strike9, pl20Type83Strike10,
    pl20Type83Strike11, pl20Type83Strike12, pl20Type83Strike13, pl20Type83Strike14,
    pl20Type83Strike8, pl20Type83Strike8, 0
};

// Actor type 84
DATA_SECTION ActorFrameEvent *pl01Type84Events[] = {
    ayameRun, ayameRun, ayameRun, ayameBack, ayameRun, ayameRun, ayameRun, pl01Type84Strike7,
    pl01Type84Strike8, pl01Type84Strike9, pl01Type84Strike10, pl01Type84Strike11,
    pl01Type84Strike12, pl01Type84Strike8, pl01Type84Strike8, pl01Type84Strike8,
    pl01Type84Strike8, 0
};

// Actor type 85
DATA_SECTION ActorFrameEvent *pl02Type85Events[] = {
    rikimaruRunCues, rikimaruRunCues, rikimaruRunCues, rikimaruBack, rikimaruRunCues, rikimaruRunCues, rikimaruRunCues,
    pl02Type85Strike7, pl02Type85Strike8, pl02Type85Strike9, pl02Type85Strike10,
    pl02Type85Strike11, pl02Type85Strike12, pl02Type85Strike8, pl02Type85Strike8,
    pl02Type85Strike8, pl02Type85Strike8, 0
};

// Actor types 39, 40
DATA_SECTION ActorFrameEvent *bs13Type39Events[] = {
    bs13Type39Walk, bs13Type39Run, bs13Type39Forward, bs13Type39Back, bs13Type39StrafePositive,
    bs13Type39StrafeNegative, bs13Type39Walk, bs10SlideEvents, bs13Type39Strike8,
    bs13Type39Strike9, bs13Type39Strike10, bs13Type39Strike8, bs13Type39Strike8,
    bs13Type39Strike8, bs13Type39Strike8, bs13Type39Strike8, bs13Type39Strike8,
    bs13Type39Footsteps17
};

// Actor types 45, 96
DATA_SECTION ActorFrameEvent *bs19Type45Events[] = {
    bs19Type45Walk, bs19Type45Run, bs19Type45Forward, bs19Type45Back, bs19Type45StrafePositive,
    bs19Type45StrafeNegative, bs19Type45Walk, bs10SlideEvents, bs19Type45Strike8,
    bs19Type45Strike9, bs19Type45Strike10, bs19Type45Strike8, bs19Type45Strike8,
    bs19Type45Strike8, bs19Type45Strike14, bs19Type45Grab15, bs19Type45Strike8,
    bs19Type45Footsteps17
};

// Actor types 104, 106
DATA_SECTION ActorFrameEvent *bs21Type104Events[] = {
    bs21Type104Walk, bs21Type104Run, bs21Type104Walk, bs21Type104Back,
    bs21Type104StrafePositive, bs21Type104StrafeNegative, bs21Type104Walk, bs21Type104Strike7,
    bs21Type104Strike8, bs21Type104Strike9, bs21Type104Strike10, bs21Type104Strike8,
    bs21Type104Strike12, bs21Type104Voice13, bs21Type104Strike14, bs21Type104Grab15,
    bs21Type104Voice16, bs21Type104Footsteps17
};

// Actor types 105, 107
DATA_SECTION ActorFrameEvent *bs22Type105Events[] = {
    bs22Type105Walk, bs22Type105Run, bs22Type105Walk, bs22Type105Back,
    bs22Type105StrafePositive, bs22Type105StrafeNegative, bs22Type105Walk, bs22Type105Strike7,
    bs22First, bs22Back, bs22Repeat, bs22Strike, bs22Finisher, bs22First, bs22First,
    bs22Type105Strike15, bs22Type105Voice16, bs22Type105Footsteps17
};

// Actor types 46, 49
DATA_SECTION ActorFrameEvent *em00Type46Events[] = {
    em00Type46Walk, em00Type46Run, em00Type46Forward, em00Type46Back, em00Type46StrafePositive,
    em00Type46StrafeNegative, em00Type46Walk, em00Type46Strike7, em00Type46Strike8,
    em00Type46Strike9, em00Type46Strike10, em00Type46Strike7, em00Type46Strike8,
    em00Type46Strike8, em00Type46Strike8, em00Type46Strike8, em00Type46Strike8,
    em00Type46Footsteps17
};

// Actor types 47, 50, 58, 66, 82, 109
DATA_SECTION ActorFrameEvent *em00Type47Events[] = {
    em00Type47Walk, em00Type47Run, em00Type47Forward, em00Type47Back, em00Type47StrafePositive,
    em00Type47StrafeNegative, em00Type47Walk, bs10SlideEvents, em00Type47Strike8,
    em00Type46Strike9, em00Type46Strike10, em00Type46Strike8, em00Type46Strike8,
    em00Type46Strike8, em00Type46Strike8, em00Type46Strike8, em00Type46Strike8,
    em00Type46Footsteps17
};

// Actor types 48, 51, 65, 110
DATA_SECTION ActorFrameEvent *em00Type48Events[] = {
    em00Type47Walk, em00Type47Run, em00Type47Forward, em00Type47Back, em00Type47StrafePositive,
    em00Type47StrafeNegative, em00Type47Walk, bs10SlideEvents, em00Type48Strike8,
    alternateSecond, alternateSingleHit, alternateDoubleHit, em00Type48Strike8,
    em00Type48Strike8, em00Type48Strike8, em00Type48Strike8, em00Type48Strike8,
    em00Type46Footsteps17
};

// Actor types 35, 38, 52, 61, 72
DATA_SECTION ActorFrameEvent *bs09Type35Events[] = {
    bs09Type35Walk, bs09Type35Run, bs09Type35Walk, bs09Type35Back, bs09Type35StrafePositive,
    bs09Type35StrafeNegative, bs09Type35Walk, bs09Type35Strike7, bs09Type35Strike8,
    bs09Type35Strike9, bs09Type35Strike10, bs09Type35Strike8, bs09Type35Strike8,
    bs09Type35Strike8, bs09Type35Strike8, bs09Type35Strike8, bs09Type35Strike16,
    bs09Type35Footsteps17
};

// Actor type 53
DATA_SECTION ActorFrameEvent *em02Type53Events[] = {
    bs09Type35Walk, bs09Type35Run, bs09Type35Walk, bs09Type35Back, bs09Type35StrafePositive,
    bs09Type35StrafeNegative, bs09Type35Walk, em02Type53Strike7, em02Type53Strike8,
    em02Type53Strike9, em02Type53Strike10, bs09Type35Strike8, bs09Type35Strike8,
    bs09Type35Strike8, bs09Type35Strike8, bs09Type35Strike8, em02Type53Strike16,
    bs09Type35Footsteps17
};

// Actor type 54
DATA_SECTION ActorFrameEvent *em03Type54Events[] = {
    ayameRun, ayameRun, ayameRun, ayameBack, ayameRun, ayameRun, ayameRun, em03Type54Strike7,
    em03Type54Strike8, em03Type54Strike9, em03Type54Strike10, em03Type54Strike11,
    em03Type54Strike8, em03Type54Strike8, em03Type54Strike8, em03Type54Strike8,
    em03Type54Strike8, bs09Type35Footsteps17
};

// Actor types 55, 98
DATA_SECTION ActorFrameEvent *em04Type55Events[] = {
    em04Type55Walk, em04Type55Run, em04Type55Walk, em04Type55Back, em04Type55StrafePositive,
    em04Type55StrafeNegative, em04Type55Walk, em04Type55Strike7, em04Type55Strike8,
    em04Type55Strike9, em04Type55Strike10, em04Type55Strike8, em04Type55Strike8,
    em04Type55Strike8, em04Type55Strike14, em04Type55Grab15, em04Type55Strike16,
    em04Type55Footsteps17
};

// Actor types 56, 99
DATA_SECTION ActorFrameEvent *em04Type56Events[] = {
    em04Type55Walk, em04Type55Run, em04Type55Walk, em04Type55Back, em04Type55StrafePositive,
    em04Type55StrafeNegative, em04Type55Walk, em04Type56Strike7, em04Type56Strike8,
    em04Type56Strike9, em04Type56Strike10, em04Type55Strike8, em04Type55Strike8,
    em04Type55Strike8, em04Type55Strike8, em04Type55Strike8, em04Type56Strike16,
    em04Type55Footsteps17
};

// Actor types 57, 59
DATA_SECTION ActorFrameEvent *em05Type57Events[] = {
    em00Type46Walk, em00Type46Run, em00Type46Forward, em00Type46Back, em00Type46StrafePositive,
    em00Type46StrafeNegative, em00Type46Walk, em05Type57Strike7, em00Type46Strike8,
    em00Type46Strike9, em00Type46Strike10, em05Type57Strike11, em00Type46Strike8,
    em00Type46Strike8, em00Type46Strike8, em00Type46Strike8, em00Type46Strike8,
    em00Type46Footsteps17
};

// Actor types 60, 76, 77, 78
DATA_SECTION ActorFrameEvent *em06Type60Events[] = {
    em06Type60Walk, em06Type60Walk, em06Type60Walk, em06Type60Walk, em06Type60Walk,
    em06Type60Walk, em06Type60Walk, em06Type60Walk, em06AttackEvents, em06AttackEvents,
    em06AttackEvents, em06AttackEvents, em06AttackEvents, em06AttackEvents, em06AttackEvents,
    em06AttackEvents, em06AttackEvents, em06Type60Walk
};

// Actor types 62, 100
DATA_SECTION ActorFrameEvent *em08Type62Events[] = {
    em08Type62Walk, em08Type62Run, em08Type62Walk, em08Type62Back, em08Type62StrafePositive,
    em08Type62StrafeNegative, em08Type62Walk, em08Type62Strike7, em08Type62Strike8,
    em08Type62Strike9, em08Type62List10, em08Type62Sounds11, em08Type62Strike8,
    em08Type62Strike8, em08Type62Strike8, em08Type62Strike8, em08Type62Strike8,
    em08Type62Footsteps17
};

// Actor type 63
DATA_SECTION ActorFrameEvent *em09Type63Events[] = {
    em09Type63Walk, em09Type63Run, em09Type63Walk, em09Type63Back, em09Type63StrafePositive,
    em09Type63StrafeNegative, em09Type63Walk, bs10SlideEvents, em09Type63Empty8,
    em09Type63Empty8, em09Type63Empty8, em09Type63Empty8, em09Type63Empty8, em09Type63Empty8,
    em09Type63Empty8, em09Type63Empty8, em09Type63Empty8, em09Type63Empty17
};

// Actor types 64, 80, 102
DATA_SECTION ActorFrameEvent *em10Type64Events[] = {
    bs09Type35Walk, bs09Type35Run, bs09Type35Walk, bs09Type35Back, bs09Type35StrafePositive,
    bs09Type35StrafeNegative, bs09Type35Walk, em10Type64Strike7, em10Type64Strike8,
    em10Type64Strike9, em10Type64Strike10, em10Type64Strike11, em10Type64Strike12,
    em10Type64Strike13, bs09Type35Strike8, bs09Type35Strike8, em10Type64Empty16,
    bs09Type35Footsteps17
};

// Actor types 10, 67, 68, 69, 70, 79
DATA_SECTION ActorFrameEvent *npc07Type10Events[] = {
    npc07Type10Walk, npc07Type10Run, npc07Type10Walk, npc07Type10Walk,
    npc07Type10StrafePositive, npc07Type10StrafeNegative, defeatType67Events, npc07Type10Walk,
    npc07Type10Grab8, npc07Type10Grab9, npc07Type10Voice10, npc07Type10Voice11,
    npc07Type10Footsteps12, npc07Type10Walk, npc07Type10Walk, npc07Type10Walk, npc07Type10Walk,
    0
};

// Actor types 71, 101
DATA_SECTION ActorFrameEvent *em28Type71Events[] = {
    ayameRun, ayameRun, ayameRun, ayameBack, ayameRun, ayameRun, ayameRun, em28Type71Strike7,
    em28Type71Strike8, em28Type71Strike9, em28Type71Strike10, em28Type71Strike11,
    em28Type71Strike12, em28Type71Strike8, em28Type71Strike8, em28Type71Strike8,
    em28Type71Strike8, bs09Type35Footsteps17
};

// Actor type 73
DATA_SECTION ActorFrameEvent *em18Type73Events[] = {
    em18Type73Walk, em18Type73Run, em18Type73Forward, em18Type73Back, em18Type73StrafePositive,
    em18Type73StrafeNegative, em18Type73Walk, em00Type46Strike7, em00Type46Strike8,
    em00Type46Strike9, em00Type46Strike10, em00Type46Strike7, em00Type46Strike8,
    em00Type46Strike8, em00Type46Strike8, em00Type46Strike8, em00Type46Strike8,
    em18Type73Effects17
};

// Actor type 74
DATA_SECTION ActorFrameEvent *em18Type74Events[] = {
    em18Type73Walk, em18Type73Run, em18Type73Forward, em18Type73Back, em18Type73StrafePositive,
    em18Type73StrafeNegative, em18Type73Walk, bs10SlideEvents, em00Type47Strike8,
    em00Type46Strike9, em00Type46Strike10, em00Type46Strike8, em00Type46Strike8,
    em00Type46Strike8, em00Type46Strike8, em00Type46Strike8, em00Type46Strike8,
    em18Type73Effects17
};

// Actor type 75
DATA_SECTION ActorFrameEvent *em18Type75Events[] = {
    em18Type73Walk, em18Type73Run, em18Type73Forward, em18Type73Back, em18Type73StrafePositive,
    em18Type73StrafeNegative, em18Type73Walk, bs10SlideEvents, em00Type48Strike8,
    alternateSecond, alternateSingleHit, alternateDoubleHit, em00Type48Strike8,
    em00Type48Strike8, em00Type48Strike8, em00Type48Strike8, em00Type48Strike8,
    em18Type73Effects17
};

// Actor type 81
DATA_SECTION ActorFrameEvent *em24Type81Events[] = {
    em00Type46Walk, em00Type46Run, em00Type46Forward, em00Type46Back, em00Type46StrafePositive,
    em00Type46StrafeNegative, em00Type46Walk, em24Type81Strike7, em24Type81Strike8,
    em24Type81Strike9, em24Type81Strike10, em24Type81Strike7, em24Type81Strike8,
    em24Type81Strike8, em24Type81Strike8, em24Type81Strike8, em24Type81Strike8,
    em00Type46Footsteps17
};

// Actor type 108
DATA_SECTION ActorFrameEvent *em29Type108Events[] = {
    em00Type46Walk, em00Type46Run, em00Type46Forward, em00Type46Back, em00Type46StrafePositive,
    em00Type46StrafeNegative, em00Type46Walk, em29Type108Strike7, em29Type108Strike8,
    em29Type108Strike9, em29Type108Strike10, em29Type108Strike7, em29Type108Strike8,
    em29Type108Strike8, em29Type108Strike8, em29Type108Strike8, em29Type108Strike8,
    em00Type46Footsteps17
};

// Actor type 111
DATA_SECTION ActorFrameEvent *em30Type111Events[] = {
    bs13Type39Walk, bs13Type39Run, bs13Type39Forward, bs13Type39Back, bs13Type39StrafePositive,
    bs13Type39StrafeNegative, bs13Type39Walk, em30Type111Strike7, em30Type111Strike8,
    em30Type111Strike9, em30Type111Strike10, em30Type111Strike7, em30Type111Strike8,
    em30Type111Strike8, em30Type111Strike8, em30Type111Strike8, em30Type111Strike8,
    bs13Type39Footsteps17
};

// Actor type 3
DATA_SECTION ActorFrameEvent *npc00Type3Events[] = {
    npc00Type3Walk, npc00Type3Run, npc00Type3Forward, npc00Type3Back, npc00Type3Walk,
    npc00Type3Walk, npc00Type3ExtraSteps, npc00Type3Walk
};

// Actor types 4, 5, 6, 7, 8, 11, 17, 18, 19, 20, 21, 22, 112
DATA_SECTION ActorFrameEvent *npc01Type4Events[] = {
    npc01Type4Walk, npc01Type4Run, npc01Type4Forward, npc01Type4Back, npc01Type4Walk,
    npc01Type4Walk, npc01Type4ExtraSteps, npc01Type4Walk
};

// Actor types 9, 12, 13, 14, 15, 16
DATA_SECTION ActorFrameEvent *npc06Type9Events[] = {
    npc06Type9Walk, npc06Type9Run, npc06Type9Forward, npc06Type9Back, npc06Type9Walk,
    npc06Type9Walk, npc06Type9ExtraSteps, npc06Type9Walk
};

// Actor types 0, 97, 103
DATA_SECTION ActorFrameEvent *rikimaruFrameEvents[] = {
    rikimaruWalk, rikimaruRunCues, rikimaruWalk, rikimaruBack, rikimaruStrafePositive,
    rikimaruStrafeNegative, rikimaruRunCues, bs10SlideEvents, rikimaruFirst, rikimaruSecond,
    rikimaruThird, rikimaruAltFinish, rikimaruAltLunge, rikimaruStrike13, rikimaruStrike14,
    rikimaruFirst, rikimaruFirst, 0
};

// Actor types 1, 95
DATA_SECTION ActorFrameEvent *ayameFrameEvents[] = {
    ayameWalk, ayameRun, ayameWalk, ayameBack, ayameStrafePositive, ayameStrafeNegative,
    ayameRun, ayameStrike7, ayameFirst, ayameSecond, ayameThird, ayameFirst, ayameFirst,
    ayameFirst, ayameFirst, ayameFirst, ayameFirst, 0
};

// Actor type 2
DATA_SECTION ActorFrameEvent *tesshuFrameEvents[] = {
    rikimaruWalk, tesshuRun, rikimaruWalk, rikimaruBack, rikimaruWalk, rikimaruWalk,
    rikimaruRunCues, tesshuStrike7, rikimaruRunCues, rikimaruRunCues, rikimaruRunCues, rikimaruRunCues,
    rikimaruRunCues, rikimaruRunCues, rikimaruRunCues, rikimaruRunCues, rikimaruRunCues, 0
};
