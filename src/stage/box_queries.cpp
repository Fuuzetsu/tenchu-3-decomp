#include "linkage.h"
#include "stage.h"
#include "stage_callbacks.h"
#include "stage_resources.h"

// Areas 15 and above can specify a centre line. Values 2 and 3
// centre Z, while 4 and 5 centre X. A return of 1 also covers
// positions outside the box after computing the centre line.

DATA_SECTION StageBox stage0Boxes[] = {
    {3090, 3320, -1450, -1600, -6870, -6910},
    {2450, 2635, -1350, -1500, -4600, -4660},
    {9710, 9750, -860, -1000, -2600, -2879},
    {8300, 8900, -450, -1100, -4050, -4100}
};

int queryStage0Box(Vec4 *position)
{
    signed char alignment = 0;
    switch ((int)currentArea) {
    case 14: case 36: case 37: case 40: case 41:
        return 1;
    case 15: alignment = 4; break;
    case 16: alignment = 5; break;
    case 17: alignment = 3; break;
    case 18: alignment = 5; break;
    }
    if (!alignment)
        return 0;
    if (missionFlags & 2)
        return 0;
    centerOnBox(&stage0Boxes[currentArea - 15], position, alignment);
    return testPlayerBox(&stage0Boxes[currentArea - 15], alignment);
}

DATA_SECTION StageBox stage1Boxes[] = {
    {7400, 7440, 0, -1200, -21386, -21432},
    {6500, 6568, 0, -1500, -22715, -22740.2f},
    {5096, 5156, 0, -1100, -22990, -23040},
    {6346, 6400, 0, -1000, -22708, -22750},
    {6330, 6385, 0, -1200, -21780, -21840},
    {6817, 6981, 0, -1200, -21650, -21719},
    {6340, 6383, 0, -1300, -20014, -20028},
    {6136, 6202, 0, -1300, -19571, -19721}
};

int queryStage1Box(Vec4 *position)
{
    signed char alignment = 0;
    signed char room = currentArea;
    switch ((int)room) {
    case 14: case 26: case 33: case 34: case 100:
    case 101: case 102: case 104:
        return 1;
    case 15: case 27:
        room = 15;
        alignment = 5;
        break;
    case 16: alignment = 4; break;
    case 17: alignment = 2; break;
    case 18: alignment = 3; break;
    case 19: alignment = 2; break;
    case 20: alignment = 5; break;
    case 21: alignment = 4; break;
    case 22: alignment = 2; break;
    }
    if (!alignment)
        return 0;
    centerOnBox(&stage1Boxes[room - 15], position, alignment);
    return testPlayerBox(&stage1Boxes[room - 15], alignment);
}

DATA_SECTION StageBox stage2Boxes[] = {
    {1660, 1795, 0, -100, -3000, -3099},
    {950, 1050, 0, -100, -3660, -3700}
};

int queryStage2Box(Vec4 *position)
{
    signed char alignment = 0;
    switch ((int)currentArea) {
    case 3: case 5: case 14:
        return 1;
    case 15: alignment = 5; break;
    case 16: alignment = 5; break;
    }
    if (!alignment)
        return 0;
    centerOnBox(&stage2Boxes[currentArea - 15], position, alignment);
    return testPlayerBox(&stage2Boxes[currentArea - 15], alignment);
}

DATA_SECTION StageBox stage3Boxes[] = {
    {7000, 7100, -330, -400, -11170, -11200},
    {7000, 7150, -300, -400, -9100, -10887},
    {6072, 6205, -940, -990, -3880, -3926},
    {6072, 6205, -940, -990, -4740, -4800},
    {6400, 6440, -940, -990, -5070, -5155},
    {7290, 7335, -940, -990, -5070, -5155},
    {10040, 10080, -840, -890, -4020, -4100},
    {16980, 17000, -235, -295, -4443, -4540},
    {8350, 8530, -1300, -1400, -4940, -4990},
    {15400, 15450, -980, -1300, -4750, -4850},
    {16000, 16200, -980, -1000, -4300, -4343},
    {16000, 16200, -980, -1000, -4550, -4600},
    {16900, 16996, -1450, -1490, -3800, -3833},
    {16900, 16996, -1450, -1490, -4369, -4415},
    {4580, 4620, -480, -550, -10135, -10180},
    {5400, 5480, -900, -930, -4175, -4200}
};

int queryStage3Box(Vec4 *position)
{
    signed char alignment = 0;
    signed char room;
    if (mission->player->position.x < 10500.0f)
        room = stageArea(&mission->player->position, 0);
    else
        room = stageArea(&mission->player->position, 1);
    switch ((int)room) {
    case 12: case 14: case 38: case 39: case 42:
    case 43: case 46: case 47: case 105: case 111:
        return 1;
    case 15: alignment = 4; break;
    case 16: alignment = 5; break;
    case 17: alignment = 5; break;
    case 18: alignment = 4; break;
    case 19: alignment = 2; break;
    case 20: alignment = 3; break;
    case 21:
        if (stageLayout != 2)
            alignment = 3;
        break;
    case 22:
        if (stageLayout != 2)
            alignment = 2;
        break;
    case 23:
        if (stageLayout != 2)
            alignment = 4;
        break;
    case 24:
        if (stageLayout != 2)
            alignment = 2;
        break;
    case 25: alignment = 5; break;
    case 26: alignment = 4; break;
    case 27: alignment = 5; break;
    case 28: alignment = 4; break;
    case 29: alignment = 3; break;
    case 30: alignment = 3; break;
    }
    if (!alignment)
        return 0;
    centerOnBox(&stage3Boxes[room - 15], position, alignment);
    return testPlayerBox(&stage3Boxes[room - 15], alignment);
}

DATA_SECTION StageBox stage4Boxes[] = {
    {3655, 3685, -4700, -4800, -8193, -8353},
    {3660, 3695, -4700, -4800, -7575, -7725},
    {9090, 9120, -5750, -5850, -6955, -7155},
    {9520, 9650, -5750, -5850, -6480, -6560},
    {10560, 10605, -3600, -3700, -11050, -11135},
    {11030, 11065, -3600, -3700, -11030, -11170}
};

int queryStage4Box(Vec4 *position)
{
    signed char alignment = 0;
    switch ((int)currentArea) {
    case 5: case 7: case 14: case 104:
        return 1;
    case 15: alignment = 3; break;
    case 16: alignment = 3; break;
    case 17: alignment = 2; break;
    case 18: alignment = 5; break;
    case 19: alignment = 2; break;
    case 20: alignment = 3; break;
    default:
        return 0;
    }
    centerOnBox(&stage4Boxes[currentArea - 15], position, alignment);
    return testPlayerBox(&stage4Boxes[currentArea - 15], alignment);
}

DATA_SECTION StageBox stage6Boxes[] = {
    {7880, 7975, -2500, -2600, -8545, -8595},
    {7300, 7457, -2500, -2600, -7852, -7912},
    {7951, 8044, -3200, -3400, -4340, -4380},
    {7090, 7141, -2650, -2750, -3853, -3930},
    {4554, 4654, -2640, -2740, -2250, -2554},
    {5162, 5200, -2640, -2740, -2255, -2554}
};

int queryStage6Box(Vec4 *position)
{
    signed char alignment = 0;
    switch ((int)currentArea) {
    case 6: case 7: case 9: case 12: case 14:
    case 101: case 102: case 106:
        return 1;
    case 15: alignment = 4; break;
    case 16: alignment = 5; break;
    case 17: alignment = 4; break;
    case 18:
        if (stageLayout != 2)
            alignment = 2;
        break;
    case 19: alignment = 2; break;
    case 20: alignment = 3; break;
    }
    if (!alignment)
        return 0;
    centerOnBox(&stage6Boxes[currentArea - 15], position, alignment);
    return testPlayerBox(&stage6Boxes[currentArea - 15], alignment);
}

DATA_SECTION StageBox stage17Boxes[] = {
    {1005, 1055, -450, -550, -5150, -5260},
    {1520, 1570, -450, -550, -5100, -5255},
    {2460, 2550, -1100, -1200, -3050, -3100},
    {1980, 2048, -1000, -1200, -2545, -2658},
    {1850, 1950, -1000, -1200, -2450, -2530},
    {1850, 1950, -1000, -1200, -2150, -2250}
};

int queryStage17Box(Vec4 *position)
{
    signed char alignment = 0;
    switch ((int)currentArea) {
    case 14:
        return 1;
    case 15: alignment = 2; break;
    case 16: alignment = 3; break;
    case 17: alignment = 4; break;
    case 18: alignment = 2; break;
    case 19: alignment = 4; break;
    case 20: alignment = 5; break;
    }
    if (!alignment)
        return 0;
    centerOnBox(&stage17Boxes[currentArea - 15], position, alignment);
    return testPlayerBox(&stage17Boxes[currentArea - 15], alignment);
}

DATA_SECTION StageBox stage29Boxes[] = {
    {8200, 8320, -400, -700, -2390, -2600},
    {3720, 3880, -400, -700, -5300, -5450},
    {8600, 8750, -900, -1200, -750, -800},
    {2165, 2329, -900, -1200, -3890, -3960}
};

int queryStage29Box(Vec4 *position)
{
    signed char alignment = 0;
    switch ((int)currentArea) {
    case 40: case 41: case 42: case 43:
        return 1;
    case 15: alignment = 3; break;
    case 16: alignment = 4; break;
    case 17: alignment = 5; break;
    case 18: alignment = 5; break;
    }
    if (!alignment)
        return 0;
    if (missionFlags & 2)
        return 0;
    centerOnBox(&stage29Boxes[currentArea - 15], position, alignment);
    return testPlayerBox(&stage29Boxes[currentArea - 15], alignment);
}
