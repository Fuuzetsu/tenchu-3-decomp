#include "actor_commands.h"
#include "enemy.h"
#include "linkage.h"

// The first entry is a frame budget. Both histories are scanned
// backwards, so the most recent part of each sequence comes first.
DATA_SECTION unsigned char slowDoubleUp[] = {25, Up, 0, Up, 0, 255};
DATA_SECTION unsigned char doubleUp[] = {15, Up, 0, Up, 0, 255};
DATA_SECTION unsigned char doubleDown[] = {15, Down, 0, Down, 0, 255};
DATA_SECTION unsigned char doubleLeft[] = {15, Left, 0, Left, 0, 255};
DATA_SECTION unsigned char doubleRight[] = {15, Right, 0, Right, 0, 255};
DATA_SECTION unsigned char downUp[] = {20, Up, Down, 0, 255};
DATA_SECTION unsigned char upDown[] = {15, Down, Up, 0, 255};
DATA_SECTION unsigned char tapDown[] = {6, Down, 0, 255};
DATA_SECTION unsigned char slowDoubleDown[] = {18, Down, 0, Down, 0, 255};
// Adjacent sequences outside the four groups referenced below.
DATA_SECTION unsigned char rightLeft[] = {18, Left, Right, 255};
DATA_SECTION unsigned char leftDownRightUp[] = {30, Up, Right, Down, Left, 0, 255};
DATA_SECTION unsigned char leftUpRightDown[] = {30, Down, Right, Up, Left, 0, 255};

DATA_SECTION unsigned char *enemyPatterns[32] = {
    doubleUp, doubleDown, doubleLeft, doubleRight, upDown, 0, 0, 0,
    slowDoubleDown, slowDoubleUp, tapDown, doubleLeft, doubleRight, 0, 0, 0,
    slowDoubleUp, downUp, 0, 0, 0, 0, 0, 0,
    doubleUp, doubleLeft, doubleRight, doubleDown, 0, 0, 0, 0
};

// Heading sequences start with a frame budget and an angular tolerance.
// A leading -1 selects camera-relative matching with the right trigger.
DATA_SECTION float doubleForward[] = {27, 0.20943952f, 6.2831855f, 0, 6.2831855f, 18.849556f};
DATA_SECTION float neutralAfterBack[] = {27, 0.7853982f, 6.2831855f, 3.1415927f, 18.849556f};
DATA_SECTION float rightBackLeft[] = {25, 0.62831855f, 1.5707964f, 3.1415927f, -1.5707964f, 18.849556f};
DATA_SECTION float leftBackRight[] = {25, 0.62831855f, -1.5707964f, 3.1415927f, 1.5707964f, 18.849556f};
DATA_SECTION float facingBackForward[] = {-1, 25, 0.7853982f, 3.1415927f, 6.2831855f, 0, 6.2831855f, 18.849556f};
DATA_SECTION float facingDoubleForward[] = {-1, 25, 0.44505897f, 0, 6.2831855f, 0, 6.2831855f, 18.849556f};

DATA_SECTION float *alternateDirections[32] = {
    rightBackLeft, leftBackRight, 0, 0, 0, 0, 0, 0,
    rightBackLeft, leftBackRight, doubleForward, facingBackForward, facingDoubleForward
};

DATA_SECTION float *standardDirections[32] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, doubleForward
};
