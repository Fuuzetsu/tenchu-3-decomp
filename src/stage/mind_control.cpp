#include "combo.h"
#include "linkage.h"
#include "skill_actions.h"

// Both characters set the puppet flag on the hit. The active joints differ.
#define CONTROL_EVENTS(mask)                                           \
    {22, FrameEffect, 1, 2}, {23, FrameFootstep, 2, 0},                 \
    {24, FrameEffect, 1, 3}, {46, FrameDamage, 1, 1},                   \
    {46, FrameBeginAttack, 0xa04080, mask}, {47, FrameEffect, 1, 2},    \
    {48, FrameVoice, 17, 0}, {49, FrameSound, 16, 0},                   \
    {49, FrameEffect, 1, 3}, {54, FrameEndAttack, 0, 0},                \
    {-1, FrameEnd, ~0u, ~0u}

DATA_SECTION ActorFrameEvent rikimaruControlEvents[] = {CONTROL_EVENTS(0xa0000)};
DATA_SECTION ActorFrameEvent ayameControlEvents[] = {CONTROL_EVENTS(0x20000)};

#define MIND_CONTROL(name, list)                 \
    void name(Actor *actor)                      \
    {                                            \
        switch (actor->phase) {                  \
        case 0:                                  \
            actor->cameraMode = 0;               \
            actor->attack.animation = 129;       \
            actor->attack.startBlend = 0;        \
            actor->landingBlend = 53;            \
            actor->events = list;                \
            actor->phaseFrame = 0;               \
            setActorAnchors(actor, 0);           \
        }                                        \
        stepCombo(actor);                        \
    }

MIND_CONTROL(rikimaruMindControl, rikimaruControlEvents)
MIND_CONTROL(ayameMindControl, ayameControlEvents)
