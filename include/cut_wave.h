#pragma once

#include "cut_actions.h"

template<int N> struct RisingColumns {
    Vec4 position[N], base[N], velocity[N];
    short tile[N];
    float size[N];
    unsigned char alpha[N];
    short timer[N], phase[N];
};

struct WaveColumns : RisingColumns<64> {};
struct RockColumns : RisingColumns<40> {};

struct WaveChips {
    Vec4 position[32], velocity[32], rotation[32];
    unsigned char alpha[32];
    short timer[32], phase[32];
};

struct CutWave : Task {
    Vec4 center;
    short unknown30, life;
    WaveColumns columns;
    WaveChips chips;
};

void updateCutWave(void *data);
void drawCutWave(void *data);
void updateWaveColumns(CutWave *effect, WaveColumns *columns);
void drawWaveColumns(CutWave *wave, WaveColumns *columns);
void renderWaveColumns(CutWave *wave, WaveColumns *columns, int screen);
void updateWaveChips(CutWave *wave, WaveChips *chips);
void drawWaveChips(CutWave *wave, WaveChips *chips);
void renderWaveChips(CutWave *wave, WaveChips *chips);

struct RisingRock : Task {
    Vec4 center;
    ModelLighting model;
    short timer, phase, life;
    RockColumns columns;
};

void updateRock(void *data);
void drawRock(void *data);
void updateRockColumns(RisingRock *effect, RockColumns *columns);
void drawRockColumns(RisingRock *rock, RockColumns *columns);
void renderRockColumns(RisingRock *rock, RockColumns *columns, int screen);
