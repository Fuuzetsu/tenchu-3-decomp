#pragma once

#include "replay_effects.h"
#include "rising_columns.h"

struct SpoutColumns : RisingColumns<32> {};

struct Spout : Task {
    Vec4 center;
    float radius;
    unsigned first, second;
    short life, dim;
    SpoutColumns columns;
};

void updateSpout(void *data);
void drawSpout(void *data);
void updateSpoutColumns(Spout *effect, SpoutColumns *columns);
void drawSpoutColumns(Spout *effect, SpoutColumns *columns);
void renderSpoutColumns(Spout *effect, SpoutColumns *columns, int screen);
