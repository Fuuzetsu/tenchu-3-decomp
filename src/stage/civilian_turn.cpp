#include "civilian.h"

// A gesture interrupts the action but still gets this frame's rotation.
// Releasing the turn button skips that last step.
#define TURN_ACTION(name, gesture, button, animation, blend, rate)     \
    void name(Actor *actor)                                          \
    {                                                                \
        switch (actor->phase) {                                      \
        case 0:                                                      \
            playActorAnimation(actor, animation, 8);                 \
            ++actor->phase;                                          \
            break;                                                   \
        case 1:                                                      \
            actor->combatFlags &= ~ChangingMovement;                 \
            if (actor->combatFlags & CivilianAlarmed) {              \
                if (tryCivilianRecovery(actor))                      \
                    break;                                           \
            } else {                                                 \
                if (gesture(actor))                                  \
                    break;                                           \
            }                                                        \
            if (!(actor->buttons & button)) {                        \
                finishActorAction(actor, blend);                     \
                actor->combatFlags |= ChangingMovement;              \
                return;                                              \
            }                                                        \
        }                                                            \
        turnActor(actor, actor->type->turnRate * rate);              \
    }

TURN_ACTION(turnNpc00Left, tryNpc00Alarm, Left, 20, 26, -1.66f)
TURN_ACTION(turnNpc00Right, tryNpc00Alarm, Right, 21, 27, 1.66f)
TURN_ACTION(turnCivilianLeft, tryCivilianGesture, Left, 20, 26, -1.66f)
TURN_ACTION(turnCivilianRight, tryCivilianGesture, Right, 21, 27, 1.66f)

#undef TURN_ACTION
