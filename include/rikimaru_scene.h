#pragma once

#include "smoke.h"

struct RikimaruScene : Task {
    short step;
    signed char loaded;
    unsigned char finished;
    int *result, musicDelay;
    const char *path;
    unsigned bytes;
    unsigned char *model, *texture, *archive;
    void *extra, *unknown44;
    int unknown48;
    Vec4 offset;
    SceneSmoke smoke;
    int unknown64, unknown68, unknown6c, unknown70;
    int choice;
    void *pages[16];
    int pageCount;
};

struct RikimaruCamera : Task {
    unsigned step;
    RikimaruScene *scene;
    int coastFrames, unknown2c;
    float stopAngle, angle, speed, unknown3c;
    Vec4 target, start, end, middle, center, eye, destination;
};

struct RikimaruBackdrop : Task {
    short step, unknown22;
    int unknown24;
    RikimaruScene *scene;
    unsigned unknown2c[3];
    unsigned char *geometry, *texture;
    ModelLighting model;
};

void updateRikimaruScene(void *data);
void moveRikimaruCamera(void *data);
void updateRikimaruBackdrop(void *data);
void closeRikimaruBackdrop(void *data);
void redrawRikimaruBackdrop(void *data);

struct LeafVortex;
struct LeafFall;
LeafVortex *createLeafVortex(const Vec4 *target, unsigned char *finished, int index);
LeafFall *createLeafFall(const Vec4 *target, unsigned char *finished);
