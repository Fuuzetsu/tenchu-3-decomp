#pragma once

#include "model_frame.h"
#include "task.h"

struct TesshuScene : Task {
    unsigned char *motion;
    // The cleanup path releases both slots. No allocation is present.
    unsigned char *unusedBuffers[2];
    Vec4 *eyes, *targets;
    int *result;
    void *page;
    unsigned char *archive, *camera;
    unsigned step;
    int frames;
    unsigned short choice;
    unsigned char loaded, finished;
    int lightFrame;
    unsigned unknown54[3];
    StageDrawNode background, grass;
};

struct Crow : Task {
    TesshuScene *scene;
    unsigned step, track, unknown2c;
    ModelLighting model;
};

struct Feather : Task {
    TesshuScene *scene;
    Vec4 *positions;
    unsigned step;
    unsigned char *mesh, *texture;
    unsigned unknown34[3];
    ModelLighting crow, model;
};

extern Vec4 crowPositions[7];
void loadTesshuScene(void *data);
void updateTesshuScene(void *data);
void updateCrow(void *data);
void updateFeather(void *data);
