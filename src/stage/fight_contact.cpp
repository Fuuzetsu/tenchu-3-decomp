#include "combat_decisions.h"

#define CONTACT_ATTACK()                        \
    cmd = ButtonB;                             \
    actor->behaviorPhase = 34;                 \
    actor->behaviorTimer = randomBelow(100);   \
    FACE_OPPONENT()

// At close range, roll to back away or attempt contact. Preserve the
// random draw even though the contact timer is replaced immediately.
#define CHECK_CLOSE_RANGE(threshold, move)                  \
    if (actor->targetDistance < 140.0f) {                    \
        if (randomBelow(100) > threshold) {                  \
            cmd = Down;                                     \
        } else {                                            \
            CONTACT_ATTACK();                               \
            actor->behaviorTimer = 10;                      \
            break;                                          \
        }                                                   \
    } else {                                                \
        cmd = move;                                         \
    }

#define EM12_TYPE67
#define PROFILE em12Type67Tactics
unsigned fightEm12Type67(Actor *actor)
#include "guard_contact.inl"
#undef EM12_TYPE67

#define PROFILE em12Type68Tactics
unsigned fightEm12Type68(Actor *actor)
#include "guard_contact.inl"

#define PROFILE em22Tactics
unsigned fightEm22(Actor *actor)
#include "guard_contact.inl"

#undef CONTACT_ATTACK
#undef CHECK_CLOSE_RANGE
