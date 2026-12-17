#pragma once

#include "enemy_responses.h"

struct GuardDialogue {
    int resumeBehavior;
    short frames[4];
    unsigned short sounds[4];
};

extern GuardDialogue guardDialogues[2][6];
int guardDialogueIndex();
