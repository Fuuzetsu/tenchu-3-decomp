#pragma once

#include "results.h"
#include "task.h"

struct ResultTask : Task {
    unsigned char unknown20[0xd4 - 0x20];
    unsigned *choice;
    int unknownD8, mode;
    unsigned char unknownE0[0x100 - 0xe0];
    unsigned short phase;
    unsigned char unknown102[0x460 - 0x102];
};
