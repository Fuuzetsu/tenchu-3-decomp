#include "stealth.h"
#include "actor_events.h"
#include "enemy.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent rikimaruFrontVictim[] = {
    {50, FrameBlendEyes, 7, 10}, {50, FrameBlendMouth, 2, 10}, {50, FrameVoice, 8, 0},
    {87, FrameChooseSound, 5, 0xded}, {87, FrameBlendEyes, 3, 10}, {87, FrameBlendMouth, 1, 10},
    {87, FrameVoice, 12, 0}, {95, FrameEffect, 5, 0}, {96, FrameHealTarget, 40, 0},
    {97, FrameFootstep, 4, 0}, {98, FrameBreakApart, 85, 0}, {100, FrameChange, 0, 0},
    {138, FrameFootstep, 7, 0}, {138, FrameEffect, 4, 1}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameFrontVictim[] = {
    {54, FrameSound, 29, 0}, {56, FrameVoice, 8, 0}, {56, FrameBlendEyes, 7, 10},
    {56, FrameBlendMouth, 2, 10}, {114, FrameBlendEyes, 3, 10}, {114, FrameBlendMouth, 1, 10},
    {114, FrameVoice, 14, 0}, {114, FrameBreakApart, 80, 0}, {114, FrameEffect, 5, 0},
    {114, FrameChooseSound, 5, 0xded}, {115, FrameHealTarget, 40, 0}, {115, FrameChange, 0, 0},
    {146, FrameFootstep, 8, 0}, {216, FrameSound, 29, 0}, {216, FrameEffect, 4, 1},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuFrontVictim[] = {
    {23, FrameSound, 67, 0}, {29, FrameVoice, 13, 0}, {29, FrameBlendEyes, 7, 10},
    {29, FrameBlendMouth, 2, 10}, {109, FrameSound, 73, 0}, {109, FrameVoice, 9, 0},
    {109, FrameBlendEyes, 3, 10}, {109, FrameBlendMouth, 1, 10}, {165, FrameChange, 0, 0},
    {167, FrameSound, 74, 0}, {180, FrameVoice, 14, 0}, {207, FrameSound, 59, 0},
    {261, FrameFootstep, 8, 0}, {261, FrameEffect, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruRearVictim[] = {
    {36, FrameBlendEyes, 3, 10}, {36, FrameBlendMouth, 3, 10},
    {36, FrameChooseSound, 49, 0xdee}, {40, FrameVoice, 8, 0}, {87, FrameBlendEyes, 2, 10},
    {87, FrameBlendMouth, 1, 10}, {87, FrameChooseSound, 3, 0xded},
    {140, FrameRandomSound, 0, 0}, {140, FrameChange, 0, 0}, {146, FrameEffect, 5, 1},
    {147, FrameHealTarget, 40, 0}, {150, FrameVoice, 14, 0}, {213, FrameFootstep, 4, 0},
    {235, FrameRandomSound, 1, 0}, {237, FrameFootstep, 7, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameRearVictim[] = {
    {29, FrameChooseSound, 49, 0xdee}, {29, FrameBlendEyes, 3, 10},
    {29, FrameBlendMouth, 3, 10}, {32, FrameVoice, 9, 0}, {89, FrameChange, 0, 0},
    {91, FrameChooseSound, 30, 0xdee}, {91, FrameVoice, 9, 0}, {92, FrameBlendEyes, 2, 10},
    {92, FrameBlendMouth, 1, 10}, {93, FrameEffect, 5, 1}, {96, FrameFootstep, 8, 0},
    {96, FrameEffect, 4, 1}, {97, FrameHealTarget, 40, 0}, {115, FrameVoice, 14, 0},
    {231, FrameSound, 59, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuRearVictim[] = {
    {12, FrameSound, 67, 0}, {12, FrameVoice, 13, 0}, {12, FrameBlendEyes, 7, 10},
    {12, FrameBlendMouth, 1, 10}, {33, FrameSound, 0xc7c, 0}, {94, FrameSound, 4, 0},
    {139, FrameSound, 3, 0}, {139, FrameVoice, 8, 0}, {187, FrameSound, 30, 0},
    {187, FrameVoice, 9, 0}, {203, FrameEffect, 5, 1}, {236, FrameChange, 0, 0},
    {245, FrameSound, 71, 0}, {245, FrameVoice, 14, 0}, {283, FrameFootstep, 8, 0},
    {283, FrameEffect, 4, 0}, {287, FrameSound, 3, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruLeftVictim[] = {
    {22, FrameRandomSound, 0, 0}, {24, FrameBlendEyes, 2, 10}, {24, FrameBlendMouth, 1, 10},
    {24, FrameVoice, 8, 0}, {73, FrameVoice, 9, 0}, {73, FrameBlendEyes, 3, 10},
    {73, FrameBlendMouth, 4, 10}, {73, FrameRandomSound, 0, 0}, {78, FrameEffect, 5, 2},
    {80, FrameChange, 0, 0}, {119, FrameRandomSound, 0, 0}, {120, FrameVoice, 10, 0},
    {121, FrameBreakApart, 85, 0}, {122, FrameHealTarget, 40, 0}, {152, FrameFootstep, 7, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameLeftVictim[] = {
    {15, FrameSound, 33, 0}, {19, FrameSound, 31, 0}, {19, FrameBlendEyes, 2, 10},
    {19, FrameBlendMouth, 1, 10}, {21, FrameVoice, 9, 0}, {54, FrameSound, 57, 0},
    {62, FrameRandomSound, 0, 0}, {62, FrameVoice, 8, 0}, {64, FrameEffect, 4, 1},
    {64, FrameBreakApart, 70, 0}, {64, FrameBlendEyes, 2, 10}, {64, FrameBlendMouth, 2, 10},
    {64, FrameEffect, 5, 2}, {65, FrameHealTarget, 40, 0}, {67, FrameChange, 0, 0},
    {117, FrameSound, 24, 0}, {140, FrameFootstep, 6, 0}, {157, FrameFootstep, 8, 0},
    {157, FrameEffect, 4, 1}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuLeftVictim[] = {
    {14, FrameSound, 67, 0}, {29, FrameSound, 0xc7a, 0}, {33, FrameVoice, 8, 0},
    {33, FrameBlendEyes, 7, 10}, {33, FrameBlendMouth, 1, 10}, {67, FrameSound, 67, 0},
    {113, FrameSound, 0xc7c, 0}, {117, FrameVoice, 9, 0}, {173, FrameSound, 65, 0},
    {199, FrameSound, 0xc7e, 0}, {201, FrameVoice, 10, 0}, {231, FrameChange, 0, 0},
    {269, FrameFootstep, 4, 0}, {295, FrameFootstep, 4, 0}, {333, FrameFootstep, 4, 0},
    {370, FrameFootstep, 8, 0}, {370, FrameEffect, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruRightVictim[] = {
    {25, FrameBlendEyes, 3, 10}, {25, FrameBlendMouth, 1, 10}, {25, FrameRandomSound, 0, 0},
    {25, FrameEffect, 6, 9}, {45, FrameVoice, 9, 0}, {70, FrameRandomSound, 0, 0},
    {72, FrameEffect, 6, 9}, {72, FrameBlendEyes, 2, 10}, {72, FrameBlendMouth, 2, 10},
    {72, FrameVoice, 9, 0}, {156, FrameBlendEyes, 3, 10}, {156, FrameBlendMouth, 4, 10},
    {156, FrameRandomSound, 0, 0}, {163, FrameBreakApart, 85, 0}, {163, FrameChange, 0, 0},
    {170, FrameEffect, 5, 3}, {170, FrameVoice, 14, 0}, {171, FrameHealTarget, 40, 0},
    {193, FrameFootstep, 7, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameRightVictim[] = {
    {8, FrameSound, 33, 0}, {23, FrameSound, 67, 0}, {25, FrameVoice, 8, 0},
    {25, FrameBlendEyes, 3, 10}, {25, FrameBlendMouth, 1, 10}, {41, FrameSound, 48, 0},
    {43, FrameVoice, 9, 0}, {51, FrameFootstep, 8, 0}, {100, FrameSound, 29, 0},
    {115, FrameRandomSound, 0, 0}, {115, FrameVoice, 9, 0}, {115, FrameEffect, 5, 3},
    {115, FrameBreakApart, 70, 0}, {115, FrameBlendEyes, 2, 10}, {115, FrameBlendMouth, 2, 10},
    {116, FrameHealTarget, 40, 0}, {136, FrameChange, 0, 0}, {146, FrameSound, 24, 0},
    {162, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuRightVictim[] = {
    {16, FrameSound, 67, 0}, {20, FrameVoice, 8, 0}, {20, FrameBlendEyes, 7, 10},
    {20, FrameBlendMouth, 1, 10}, {88, FrameSound, 0xc7c, 0}, {140, FrameSound, 3, 0},
    {140, FrameVoice, 8, 0}, {170, FrameSound, 0xc7e, 0}, {174, FrameVoice, 10, 0},
    {229, FrameChange, 0, 0}, {294, FrameFootstep, 8, 0}, {294, FrameEffect, 4, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruAirVictim[] = {
    {15, FrameChooseSound, 49, 0xdee}, {15, FrameBlendEyes, 3, 10},
    {15, FrameBlendMouth, 3, 10}, {19, FrameVoice, 9, 0}, {62, FrameBlendEyes, 2, 10},
    {62, FrameBlendMouth, 1, 10}, {62, FrameChooseSound, 3, 0xded}, {62, FrameVoice, 8, 0},
    {103, FrameChange, 0, 0}, {104, FrameRandomSound, 0, 0}, {109, FrameVoice, 14, 0},
    {123, FrameEffect, 5, 4}, {124, FrameHealTarget, 40, 0}, {194, FrameFootstep, 7, 0},
    {199, FrameRandomSound, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameAirVictim[] = {
    {9, FrameSound, 33, 0}, {24, FrameSound, 67, 0}, {27, FrameVoice, 8, 0},
    {27, FrameBlendEyes, 7, 10}, {27, FrameBlendMouth, 1, 10}, {81, FrameSound, 48, 0},
    {91, FrameSound, 32, 0}, {91, FrameVoice, 9, 0}, {91, FrameSound, 0xc7e, 0},
    {92, FrameHealTarget, 40, 0}, {120, FrameChange, 0, 0}, {171, FrameFootstep, 6, 0},
    {180, FrameVoice, 14, 0}, {223, FrameFootstep, 8, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuAirVictim[] = {
    {10, FrameSound, 33, 0}, {20, FrameFootstep, 8, 0}, {20, FrameEffect, 4, 0},
    {20, FrameBlendEyes, 7, 10}, {20, FrameBlendMouth, 1, 10}, {80, FrameSound, 0xc7a, 0},
    {130, FrameSound, 3, 0}, {130, FrameVoice, 8, 0}, {157, FrameSound, 0xc7e, 0},
    {157, FrameVoice, 10, 0}, {203, FrameFootstep, 8, 0}, {203, FrameSound, 33, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruStepVictim[] = {
    {1, FrameSound, 67, 0}, {6, FrameVoice, 8, 0}, {6, FrameBlendEyes, 7, 10},
    {6, FrameBlendMouth, 1, 10}, {61, FrameSound, 58, 0}, {66, FrameChooseSound, 49, 0xdee},
    {66, FrameVoice, 9, 0}, {66, FrameBlendEyes, 7, 10}, {66, FrameBlendMouth, 2, 10},
    {96, FrameChooseSound, 3, 0xded}, {96, FrameVoice, 9, 0}, {134, FrameHealTarget, 40, 0},
    {134, FrameChooseSound, 30, 0xdee}, {141, FrameEffect, 5, 1}, {150, FrameVoice, 14, 0},
    {162, FrameSound, 6, 0}, {162, FrameChange, 0, 0}, {174, FrameFootstep, 8, 0},
    {174, FrameEffect, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameStepVictim[] = {
    {1, FrameSound, 33, 0}, {6, FrameVoice, 8, 0}, {6, FrameBlendEyes, 7, 10},
    {6, FrameBlendMouth, 2, 10}, {67, FrameSound, 0xc7e, 0}, {70, FrameVoice, 9, 0},
    {70, FrameBlendEyes, 7, 10}, {70, FrameBlendMouth, 1, 10}, {118, FrameSound, 67, 0},
    {145, FrameChange, 0, 0}, {145, FrameSound, 6, 0}, {150, FrameVoice, 14, 0},
    {150, FrameFootstep, 8, 0}, {150, FrameEffect, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuStepVictim[] = {
    {1, FrameSound, 67, 0}, {6, FrameVoice, 8, 0}, {6, FrameBlendEyes, 7, 10},
    {6, FrameBlendMouth, 1, 10}, {75, FrameVoice, 9, 0}, {128, FrameSound, 65, 0},
    {133, FrameSound, 73, 0}, {133, FrameVoice, 8, 0}, {133, FrameBlendEyes, 7, 10},
    {133, FrameBlendMouth, 1, 10}, {162, FrameChange, 0, 0}, {168, FrameVoice, 8, 0},
    {168, FrameSound, 74, 0}, {200, FrameVoice, 14, 0}, {214, FrameChange, 0, 0},
    {217, FrameSound, 6, 0}, {236, FrameFootstep, 8, 0}, {236, FrameEffect, 4, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

// Victim motions come from the attacker's shared bank. Its body
// category selects the timing even when the victim is another player.
#define VICTIM_ACTION(name, angle, animation)                              \
    void name(Actor *actor)                                               \
    {                                                                     \
        switch (actor->phase) {                                           \
        case 0:                                                           \
            switch (actor->stealth.other->category) {                     \
            default: actor->events = rikimaru##angle##Victim; break;      \
            case 3: actor->events = ayame##angle##Victim; break;           \
            case 4: actor->events = tesshu##angle##Victim;                 \
            }                                                             \
            playSharedAnimation(actor, animation, 0);                     \
        }                                                                 \
        stepStealthVictim(actor);                                         \
    }

VICTIM_ACTION(frontStealthVictim, Front, 86)
VICTIM_ACTION(rearStealthVictim, Rear, 88)
VICTIM_ACTION(leftStealthVictim, Left, 90)
VICTIM_ACTION(rightStealthVictim, Right, 92)
VICTIM_ACTION(airStealthVictim, Air, 95)
VICTIM_ACTION(acrossStepVictim, Step, 97)

void stepStealthVictim(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x80000;
        actor->combatFlags |= 0x30000;
        actor->alertState = 16;
        actor->targetDistance = 10000000;
        actor->lighting.frame = 0;
        actor->lighting.motionFlags |= 1;
        actor->combatFlags |= 64;
        actor->flags |= AnchorsSet;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setJointAnchors(actor);
        startActorDrop(actor);
        actor->releasePhase = 0;
        ++actor->phase;
        break;
    case 1:
        if (!stepActorDrop(actor, 5, 0.2f))
            break;
        finishActorDrop(actor);
        actor->alertState = 16;
        actor->lighting.viewDetail[1] = 1;
        actor->lighting.viewDetail[0] = 1;
        ++actor->phase;
    case 2:
        setActorAction(actor, 24);
        clearAttachmentHighlight(actor->attachment);
    }
    playFrameEvents(actor, actor->events);
}
