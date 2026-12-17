#include "bs05_actions.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent bs05Walk[] = {
    {43, FrameEffect, 1, 2}, {43, FrameFootstep, 2, 0}, {85, FrameEffect, 1, 3},
    {85, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs05Run[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs05Back[] = {
    {30, FrameEffect, 1, 3}, {30, FrameFootstep, 2, 0}, {57, FrameEffect, 1, 2},
    {57, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs05StrafePositive[] = {
    {28, FrameEffect, 1, 3}, {28, FrameFootstep, 2, 0}, {55, FrameEffect, 1, 2},
    {55, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs05StrafeNegative[] = {
    {26, FrameEffect, 1, 2}, {26, FrameFootstep, 4, 0}, {55, FrameEffect, 1, 3},
    {55, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs05Stride[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 4, 0}, {27, FrameEffect, 1, 3},
    {27, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs05Empty[] = {
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs05Opening[] = {
    {4, FrameRandomSound, 1, 0}, {4, FrameVoice, 15, 0}, {7, FrameVisibility, 1, 0},
    {7, FrameVisibility, 1, 1}, {7, FrameDamage, 12, 12}, {7, FrameBeginAttack, 0, 0x10000},
    {12, FrameVisibility, 1, 0}, {20, FrameEndAttack, 0, 0}, {27, FrameVisibility, 1, 1},
    {44, FrameVisibility, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs05Followup[] = {
    {3, FrameRandomSound, 1, 0}, {3, FrameVoice, 15, 0}, {4, FrameVisibility, 1, 0},
    {4, FrameVisibility, 1, 1}, {10, FrameDamage, 15, 15}, {10, FrameBeginAttack, 65, 0x10000},
    {17, FrameEndAttack, 0, 0}, {19, FrameVisibility, 1, 0}, {61, FrameVisibility, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs05StrikeEvents[] = {
    {15, FrameVisibility, 1, 0}, {15, FrameRandomSound, 1, 0}, {15, FrameVoice, 15, 0},
    {16, FrameVisibility, 1, 1}, {17, FrameDamage, 20, 20},
    {17, FrameBeginAttack, 0x1001, 0x10000}, {27, FrameEndAttack, 0, 0},
    {73, FrameVisibility, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs05RushEvents[] = {
    {2, FrameDamage, 5, 5}, {2, FrameBeginAttack, 640, 0x70000}, {2, FrameVoice, 22, 0},
    {23, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs05CaptureEvents[] = {
    {1, FrameSound, 4, 0}, {1, FrameSubjectVoice, 8, 0}, {146, FrameSound, 63, 0},
    {350, FrameSound, 45, 0}, {364, FrameVisibility, 0, 0}, {373, FrameSubjectVoice, 11, 0},
    {375, FrameParamCallback, (unsigned)(unsigned long)bs05CaptureHit, 25},
    {375, FrameCutEffect, 20, 2},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs05AlternateStrike[] = {
    {0, FrameVisibility, 1, 0}, {0, FrameDamage, 5, 5}, {0, FrameBeginAttack, 0xf0280, 0x70000},
    {1, FrameVisibility, 1, 1}, {1, FrameVoice, 21, 0}, {18, FrameEndAttack, 0, 0},
    {63, FrameVisibility, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent *bs05Events[] = {
    bs05Walk, bs05Run, bs05Walk,
    bs05Back, bs05StrafePositive, bs05StrafeNegative,
    bs05Walk, bs05Empty, bs05Opening,
    bs05Followup, bs05Opening, bs05StrikeEvents,
    bs05Opening, bs05Opening, bs05RushEvents,
    bs05CaptureEvents, bs05Opening, bs05Stride
};

DATA_SECTION ActorFrameEvent *bs05AlternateEvents[] = {
    bs05Walk, bs05Run, bs05Walk,
    bs05Back, bs05StrafePositive, bs05StrafeNegative,
    bs05Walk, bs05Empty, bs05Opening,
    bs05Followup, bs05Opening, bs05StrikeEvents,
    bs05Opening, bs05Opening, bs05AlternateStrike,
    bs05Opening, bs05Opening, bs05Stride
};
