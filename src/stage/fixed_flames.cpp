#include "fixed_flames.h"
#include "stage_props.h"

void placeStage3Flames()
{
    fixedFlameCounts[0] = 4;
    createCandles(stage3Candles0, 0, &fixedFlameCounts[0], 4, 0x5);
    fixedFlameCounts[1] = 3;
    createCandles(stage3Candles1, 0, &fixedFlameCounts[1], 3, 0x5);
    fixedFlameCounts[2] = 6;
    createCandles(stage3Candles2, 0, &fixedFlameCounts[2], 6, 0x15);
    if (!stageLayout) {
        fixedFlameCounts[3] = 1;
        createTorches(stage3Torches3, 0, &fixedFlameCounts[3], 1, 0x15);
    }
}

void placeStage5Flames()
{
    fixedFlameCounts[0] = 86;
    createCandles(stage5Candles0, 0, &fixedFlameCounts[0], 86, 0x2);
    fixedFlameCounts[1] = 82;
    createCandles(stage5Candles1, 0, &fixedFlameCounts[1], 82, 0x2);
    fixedFlameCounts[2] = 34;
    createCandles(stage5Candles2, 0, &fixedFlameCounts[2], 34, 0x1);
    fixedFlameCounts[3] = 7;
    createCandles(stage5Candles3, 0, &fixedFlameCounts[3], 7, 0x1);
    fixedFlameCounts[4] = 15;
    createCandles(stage5Candles4, 0, &fixedFlameCounts[4], 15, 0x1);
    fixedFlameCounts[5] = 13;
    createCandles(stage5Candles5, 0, &fixedFlameCounts[5], 13, 0x1);
    fixedFlameCounts[6] = 9;
    createCandles(stage5Candles6, 0, &fixedFlameCounts[6], 9, 0x2);
    fixedFlameCounts[7] = 22;
    createCandles(stage5Candles7, 0, &fixedFlameCounts[7], 22, 0x1);
    fixedFlameCounts[8] = 32;
    createCandles(stage5Candles8, 0, &fixedFlameCounts[8], 32, 0x1);
    fixedFlameCounts[9] = 13;
    createCandles(stage5Candles9, 0, &fixedFlameCounts[9], 13, 0x1);
    fixedFlameCounts[10] = 2;
    createLanterns(stage5Lanterns10, 0, &fixedFlameCounts[10], 2, 0x4);
    fixedFlameCounts[11] = 21;
    createLanterns(stage5Lanterns11, 0, &fixedFlameCounts[11], 21, 0x4);
    fixedFlameCounts[12] = 3;
    createTorches(stage5Torches12, 0, &fixedFlameCounts[12], 3, 0x10);
}

void placeStage6Flames()
{
    fixedFlameCounts[0] = 25;
    createCandles(stage6Candles0, 0, &fixedFlameCounts[0], 25, 0x6);
    fixedFlameCounts[1] = 33;
    createCandles(stage6Candles1, 0, &fixedFlameCounts[1], 33, 0x1);
    fixedFlameCounts[2] = 4;
    createCandles(stage6Candles2, 0, &fixedFlameCounts[2], 4, 0x21);
    fixedFlameCounts[3] = 22;
    createCandles(stage6Candles3, 0, &fixedFlameCounts[3], 22, 0x1);
    fixedFlameCounts[4] = 2;
    createCandles(stage6Candles4, 0, &fixedFlameCounts[4], 2, 0x1);
}

void placeStage7Flames()
{
    fixedFlameCounts[0] = 11;
    createCandles(stage7Candles0, 0, &fixedFlameCounts[0], 11, 0x25);
    fixedFlameCounts[1] = 22;
    createCandles(stage7Candles1, 0, &fixedFlameCounts[1], 22, 0x5);
    fixedFlameCounts[2] = 22;
    createCandles(stage7Candles2, 0, &fixedFlameCounts[2], 22, 0x25);
    fixedFlameCounts[3] = 7;
    createLanterns(stage7Lanterns3, 0, &fixedFlameCounts[3], 7, 0x24);
    fixedFlameCounts[4] = 13;
    createLanterns(stage7Lanterns4, 0, &fixedFlameCounts[4], 13, 0x24);
}

void placeStage8Flames()
{
    fixedFlameCounts[0] = 14;
    createCandles(stage8Candles0, 0, &fixedFlameCounts[0], 14, 0x5);
    fixedFlameCounts[1] = 9;
    createCandles(stage8Candles1, 0, &fixedFlameCounts[1], 9, 0x5);
    fixedFlameCounts[2] = 6;
    createCandles(stage8Candles2, 0, &fixedFlameCounts[2], 6, 0x5);
    fixedFlameCounts[3] = 9;
    createCandles(stage8Candles3, 0, &fixedFlameCounts[3], 9, 0x5);
    fixedFlameCounts[4] = 14;
    createCandles(stage8Candles4, 0, &fixedFlameCounts[4], 14, 0x5);
}

void placeStage9Flames()
{
    fixedFlameCounts[0] = 11;
    createCandles(stage9Candles0, 0, &fixedFlameCounts[0], 11, 0x5);
    fixedFlameCounts[1] = 14;
    createCandles(stage9Candles1, 0, &fixedFlameCounts[1], 14, 0x5);
    fixedFlameCounts[2] = 14;
    createCandles(stage9Candles2, 0, &fixedFlameCounts[2], 14, 0x5);
    fixedFlameCounts[3] = 9;
    createCandles(stage9Candles3, 0, &fixedFlameCounts[3], 9, 0x5);
    fixedFlameCounts[4] = 5;
    createCandles(stage9Candles4, 0, &fixedFlameCounts[4], 5, 0x5);
}

void placeStage29Flames()
{
    fixedFlameCounts[0] = 17;
    createCandles(stage29Candles0, 0, &fixedFlameCounts[0], 17, 0x5);
    fixedFlameCounts[1] = 7;
    createCandles(stage29Candles1, 0, &fixedFlameCounts[1], 7, 0x5);
}

void placeStage30Flames()
{
    fixedFlameCounts[0] = 13;
    createCandles(stage30Candles0, 0, &fixedFlameCounts[0], 13, 0x5);
    fixedFlameCounts[1] = 15;
    createCandles(stage30Candles1, 0, &fixedFlameCounts[1], 15, 0x5);
    fixedFlameCounts[2] = 1;
    createCandles(stage30Candles2, 0, &fixedFlameCounts[2], 1, 0x5);
}
