#pragma once

// The equipment check runs once. Subsequent frames enter the chosen attack
// directly until setActorAction replaces the callback.
#define SELECT_ATTACK(name, normal, alternate)        \
    void name(Actor *actor)                          \
    {                                                \
        switch (actor->attachment->id) {             \
        default:                                     \
            actor->updateAction = normal;            \
            normal(actor);                           \
            break;                                   \
        case 17: case 21:                            \
            actor->updateAction = alternate;         \
            alternate(actor);                        \
        }                                            \
    }
