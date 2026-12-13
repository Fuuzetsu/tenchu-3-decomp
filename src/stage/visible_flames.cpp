#include "fixed_flames.h"
#include "game_state.h"
#include "linkage.h"
#include "stage.h"
#include "stage_props.h"

DATA_SECTION Vec4 stage6FlameContact = {3418, -4893, -1963, 1};

#define SHOW(batch, mask, total) \
    if (activeAreaMask & mask) \
        fixedFlameCounts[batch] = total; \
    else \
        fixedFlameCounts[batch] = 0

void updateStage3Flames()
{
    SHOW(0, 0x9000000, 4);
    SHOW(1, 0x40, 3);
    SHOW(2, 0x400, 6);
    if (!stageLayout) {
        if (missionFlags & 1) {
            if (!stageEventIndex)
                fixedFlameCounts[3] = 1;
            else
                fixedFlameCounts[3] = 0;
        } else {
            fixedFlameCounts[3] = 0;
        }
    }
}

void updateStage5Flames()
{
    for (int i = 0; i < 13; ++i)
        fixedFlameCounts[i] = 0;
    if (activeAreaMask & 0x10) fixedFlameCounts[0] = 86;
    if (activeAreaMask & 0x20000) fixedFlameCounts[1] = 82;
    if (activeAreaMask & 0xc) fixedFlameCounts[2] = 34;
    if (activeAreaMask & 0x10) fixedFlameCounts[3] = 7;
    if (activeAreaMask & 0xe0) fixedFlameCounts[4] = 15;
    if (activeAreaMask & 0x600) fixedFlameCounts[5] = 13;
    if (activeAreaMask & 0x800) fixedFlameCounts[6] = 9;
    if (activeAreaMask & 0x3800) fixedFlameCounts[7] = 22;
    if (activeAreaMask & 0x4000) fixedFlameCounts[8] = 32;
    if (activeAreaMask & 0x18000) fixedFlameCounts[9] = 13;
    if (activeAreaMask & 0x10) fixedFlameCounts[10] = 2;
    if (activeAreaMask & 0x20000) fixedFlameCounts[11] = 21;
    if (activeAreaMask & 2) fixedFlameCounts[12] = 3;
}

void updateStage6Flames()
{
    if (activeAreaMask & 0x20000) {
        fixedFlameCounts[0] = 25;
        flameContacts.count = 1;
        copyVector(&flameContacts.positions[0], &stage6FlameContact);
    } else {
        fixedFlameCounts[0] = 0;
    }
    SHOW(1, 0x3000, 33);
    SHOW(2, 0x901c, 4);
    SHOW(3, 0x41e0, 22);
    SHOW(4, 0x110000, 2);
}

void updateStage7Flames()
{
    SHOW(2, 0x1000, 22);
    SHOW(3, 0x104100, 7);
    SHOW(4, 0x50400, 7);
}

void updateStage8Flames()
{
    SHOW(0, 0x102, 14);
    SHOW(1, 4, 9);
    SHOW(2, 0x200, 6);
    SHOW(3, 8, 9);
    SHOW(4, 0x70, 14);
}

void updateStage9Flames()
{
    SHOW(0, 2, 11);
    SHOW(1, 0xc, 14);
    SHOW(2, 0x70, 14);
    SHOW(3, 0x80, 9);
    SHOW(4, 0x100, 5);
}

#undef SHOW

void updateStage29Flames()
{
    if (activeAreaMask == 0)
        fixedFlameCounts[0] = 17;
    else
        fixedFlameCounts[0] = 0;
    if (activeAreaMask == 1)
        fixedFlameCounts[1] = 7;
    else
        fixedFlameCounts[1] = 0;
}

void updateStage30Flames()
{
    fixedFlameCounts[0] = 13;
    fixedFlameCounts[1] = 15;
    fixedFlameCounts[2] = 1;
}
