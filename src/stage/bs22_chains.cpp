#include "bs22_actions.h"
#include "enemy.h"
#include "linkage.h"

DATA_SECTION AttackWindow bs22Windows[] = {
    {26, 43, 2}, {29, 34, 2}, {30, 51, 2}, {33, 49, 2}, {255, 0, 2}
};

DATA_SECTION ActorFrameEvent bs22First[] = {
    {8, FrameVisibility, 1, 1}, {12, FrameVoice, 15, 0}, {13, FrameRandomSound, 1, 0},
    {14, FrameDamage, 5, 5}, {14, FrameBeginAttack, 0x100000, 0x10000},
    {18, FrameEndAttack, 0, 0}, {19, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent bs22Back[] = {
    {21, FrameVisibility, 1, 1}, {22, FrameVoice, 15, 0}, {24, FrameDamage, 5, 5},
    {24, FrameBeginAttack, 0x100000, 0x10000}, {26, FrameRandomSound, 1, 0},
    {29, FrameEndAttack, 0, 0}, {38, FrameDamage, 10, 10},
    {38, FrameBeginAttack, 0x100003, 0x10000}, {38, FrameRandomSound, 1, 0},
    {38, FrameVoice, 15, 0}, {41, FrameEndAttack, 0, 0}, {42, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent bs22Repeat[] = {
    {9, FrameVisibility, 1, 1}, {12, FrameDamage, 5, 5},
    {12, FrameBeginAttack, 0x100000, 0x10000}, {16, FrameRandomSound, 2, 0},
    {16, FrameVoice, 16, 0}, {22, FrameEndAttack, 0, 0}, {24, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent bs22Strike[] = {
    {4, FrameVisibility, 1, 1}, {20, FrameDamage, 3, 3},
    {20, FrameBeginAttack, 0x100000, 0x10000}, {21, FrameRandomSound, 2, 0},
    {21, FrameVoice, 16, 0}, {25, FrameEndAttack, 0, 0}, {29, FrameDamage, 5, 5},
    {29, FrameBeginAttack, 0x100000, 0x10000}, {31, FrameRandomSound, 2, 0},
    {33, FrameEndAttack, 0, 0}, {38, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent bs22Finisher[] = {
    {28, FrameVoice, 16, 0}, {29, FrameVisibility, 1, 1}, {29, FrameDamage, 8, 8},
    {29, FrameBeginAttack, 0x100002, 0x10000}, {30, FrameRandomSound, 2, 0},
    {36, FrameEndAttack, 0, 0}, {43, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

// Each clip has its own input window. Multiple routes can enter the
// same clip at different phases, especially the repeated swing (118).
#define QUEUE_CLIP(clip, reader, advance, frames)        \
    actor->attack.animation = clip;                     \
    actor->attack.readInput = pollChainAction;          \
    actor->attack.nextInput = reader;                   \
    actor->attack.nextWindow = &bs22Windows[clip - 116];\
    advance;                                            \
    actor->attack.followup = ChainContinue;             \
    actor->attack.blend = frames

#define BS22_GUARD
#include "bs22_chains.inl"
#undef BS22_GUARD
#include "bs22_chains.inl"
