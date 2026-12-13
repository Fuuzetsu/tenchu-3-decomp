#pragma once

#include "actor_events.h"

enum PoemLayers { PoemEdge = 1, PoemBody = 2 };

struct Poem : Task {
    int phase, frame;
    float left, top, right, bottom, columnWidth, height, u, alpha;
    unsigned layers;
    float edge[6];
    int angle, stop;
};

void updatePoem(void *task);
void drawPoem(void *task);
void renderPoem(Poem *poem);
