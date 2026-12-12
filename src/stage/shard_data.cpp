#include "stage_props.h"
#include "linkage.h"

// The first word is the piece count. Launch reads and skips it, but
// model setup indexes from the start of the record, including that word.
DATA_SECTION unsigned barrelPieces[] = {
    10, 0xc630, 0xc9a0, 0xcd50, 0xcff0, 0xd130, 0xc630, 0xc9a0, 0xcd50, 0xcff0, 0xd130
};
DATA_SECTION unsigned jarPieces[] = {
    10, 0x1b570, 0x1a040, 0x1a680, 0x1ae30, 0x19c90, 0x1a040, 0x1ae30, 0x1b570, 0x1a680, 0x19c90
};
DATA_SECTION unsigned jarPieces4[] = {
    8, 0x11550, 0x11e10, 0x12450, 0x12c00, 0x13340, 0x11e10, 0x12c00, 0x12450
};
DATA_SECTION unsigned emptyPieces0[2] = {};
DATA_SECTION unsigned emptyPieces1[1] = {};
DATA_SECTION unsigned emptyPieces2[1] = {};
DATA_SECTION unsigned emptyPieces3[1] = {};
DATA_SECTION unsigned emptyPieces4[1] = {};
DATA_SECTION unsigned *pieces0[] = {
    barrelPieces, barrelPieces, jarPieces, jarPieces, jarPieces,
    emptyPieces0, emptyPieces1, emptyPieces2
};
DATA_SECTION unsigned *pieces3[] = {emptyPieces3, emptyPieces4};
DATA_SECTION unsigned *pieces4[] = {0, jarPieces4, jarPieces4, jarPieces4, 0};
DATA_SECTION unsigned *pieces29[] = {jarPieces, jarPieces, barrelPieces, 0};
DATA_SECTION unsigned *pieces30[] = {jarPieces, jarPieces, barrelPieces, 0};
DATA_SECTION unsigned **shardOffsets[31] = {
    pieces0, 0, 0, pieces3, pieces4, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    pieces0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, pieces0, pieces29, pieces30
};
DATA_SECTION ShardSlot shardSlots[16] = {};

int freeShardSlot()
{
    int i;
    for (i = 0; i < 16; ++i) {
        if (!(shardSlots[i].flags & ShardActive))
            break;
    }
    if (i == 16)
        return -1;
    return i;
}
