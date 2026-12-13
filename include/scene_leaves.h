#pragma once

#include "task.h"
#include "game_math.h"

struct LeafSource : Task {
    union {
        struct { short step, index; } vortex;
        int step;
    };
    int closing;
    unsigned char *finished;
};

struct LeafVortex : LeafSource {
    float speed;
    Matrix4 transform;
    Vec4 position, rotation;
};

struct LeafFall : LeafSource {
    int frames;
    Vec4 position;
};

struct SceneLeaf : Task {
    Matrix4 unused;
    Vec4 position;
    union {
        Vec4 rotation;
        float angles[4];
    };
    LeafSource *owner;
    short unknown84, spin, motion, drift;
    float height, velocity, acceleration;
    int frames;
    unsigned flags;
    float radius, angle, speed;
    float unusedAC, unusedB0, unusedB4;
    int unusedB8;
    float unusedBC, unusedC0;
    float spinRate[4];
    int spinFrames[4];
};

enum { FreeLeaf = 1 };

extern Vec4 leafView;
LeafVortex *createLeafVortex(const Vec4 *target, unsigned char *finished, int index);
LeafFall *createLeafFall(const Vec4 *target, unsigned char *finished);
void updateLeafVortex(void *data);
void updateLeafFall(void *data);
SceneLeaf *createSceneLeaf(void *data, int mode);
void updateSceneLeaf(void *data);
