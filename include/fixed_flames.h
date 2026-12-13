#pragma once

#include "stage_lights.h"

// The task retains a pointer to the active count. An area change
// hides a whole batch by clearing that count without freeing it.
extern short fixedFlameCounts[13];

extern Vec4 stage2Candles0[17];
extern Vec4 stage2Candles1[6];
extern Vec4 stage2Candles2[8];

void placeStage3Flames();
extern Vec4 stage3Candles0[4];
extern Vec4 stage3Candles1[3];
extern Vec4 stage3Candles2[6];
extern Vec4 stage3Torches3[1];

void placeStage5Flames();
extern Vec4 stage5Candles0[86];
extern Vec4 stage5Candles1[82];
extern Vec4 stage5Candles2[34];
extern Vec4 stage5Candles3[7];
extern Vec4 stage5Candles4[15];
extern Vec4 stage5Candles5[13];
extern Vec4 stage5Candles6[9];
extern Vec4 stage5Candles7[22];
extern Vec4 stage5Candles8[32];
extern Vec4 stage5Candles9[13];
extern Vec4 stage5Lanterns10[2];
extern Vec4 stage5Lanterns11[21];
extern Vec4 stage5Torches12[3];

void placeStage6Flames();
extern Vec4 stage6Candles0[25];
extern Vec4 stage6Candles1[33];
extern Vec4 stage6Candles2[4];
extern Vec4 stage6Candles3[22];
extern Vec4 stage6Candles4[2];

void placeStage7Flames();
extern Vec4 stage7Candles0[11];
extern Vec4 stage7Candles1[22];
extern Vec4 stage7Candles2[22];
extern Vec4 stage7Lanterns3[7];
extern Vec4 stage7Lanterns4[13];

void placeStage8Flames();
extern Vec4 stage8Candles0[14];
extern Vec4 stage8Candles1[9];
extern Vec4 stage8Candles2[6];
extern Vec4 stage8Candles3[9];
extern Vec4 stage8Candles4[14];

void placeStage9Flames();
extern Vec4 stage9Candles0[11];
extern Vec4 stage9Candles1[14];
extern Vec4 stage9Candles2[14];
extern Vec4 stage9Candles3[9];
extern Vec4 stage9Candles4[5];

extern Vec4 stage17Candles0[16];
extern Vec4 stage17Lanterns1[4];
extern Vec4 stage17Lanterns2[4];

void placeStage29Flames();
extern Vec4 stage29Candles0[17];
extern Vec4 stage29Candles1[7];

void placeStage30Flames();
extern Vec4 stage30Candles0[13];
extern Vec4 stage30Candles1[15];
extern Vec4 stage30Candles2[1];

void updateStage3Flames();
void updateStage5Flames();
void updateStage6Flames();
void updateStage7Flames();
void updateStage8Flames();
void updateStage9Flames();
void updateStage29Flames();
void updateStage30Flames();
