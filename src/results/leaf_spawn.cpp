#include "scene_leaves.h"

// Ten-unit radius bands. Angular speed decreases towards the outside.
struct LeafSpeed {
    float base, spread;
};

LeafSpeed leafSpeed[24] = {
    {4, .6f}, {3.5f, .45f}, {3.1f, .4f}, {2.7f, .3f},
    {2.4f, .2f}, {2.15f, .14f}, {1.93f, .14f}, {1.72f, .14f},
    {1.52f, .12f}, {1.34f, .12f}, {1.16f, .12f}, {1, .1f},
    {.85f, .1f}, {.7f, .1f}, {.55f, .1f}, {.42f, .1f},
    {.3f, .1f}, {.2f, .1f}, {.1f, .08f}, {.07f, .06f},
    {.05f, .02f}, {.05f, .02f}, {.05f, .02f}, {.05f, .02f}
};

struct LeafMode {
    short spin, drift, motion, unused;
};

LeafMode leafModes[6] = {
    {10, 10, 20, 0}, {10, 10, 20, 0}, {10, 11, 20, 0},
    {10, 0, 10, 0}, {10, 0, 10, 0}, {10, 0, 10, 0}
};

SceneLeaf *createSceneLeaf(void *data, int mode)
{
    LeafSource *owner = (LeafSource *)data;
    int band;
    SceneLeaf *current = (SceneLeaf *)createTask(updateSceneLeaf, 18, sizeof(SceneLeaf), "leaf");
    if (current) {
        current->owner = owner;
        current->flags = 0;
        current->spin = leafModes[mode].spin;
        current->drift = leafModes[mode].drift;
        current->motion = leafModes[mode].motion;
        switch (mode) {
        case 0:
            current->position.x = randomUnit() * 1200 - 400;
            current->position.z = randomUnit() * 1600 - 700;
            current->position.w = 1;
            current->height = -(randomUnit() * 50 + 350);
            current->flags |= FreeLeaf;
            break;
        case 1:
            current->position.x = randomUnit() * 1000 - 300;
            current->position.z = randomUnit() * 1500 - 700;
            current->position.w = 1;
            current->height = -(randomUnit() * 200);
            current->flags |= FreeLeaf;
            break;
        case 2:
            current->position.x = randomUnit() * 100 + 600;
            current->position.z = -(randomUnit() * 700);
            current->position.w = 1;
            current->height = -(randomUnit() * 350 + 200);
            current->flags |= FreeLeaf;
            break;
        default:
            current->height = (randomUnit() * 200 - 100) + -300;
        }
        current->rotation.x = 0;
        current->rotation.y = 0;
        current->rotation.z = 0;
        current->rotation.w = 0;
        current->radius = randomUnit() < .2f ? randomUnit() * 140 + 50 : randomUnit() * 120 + 5;
        current->angle = randomUnit() * 360;
        band = (int)(current->radius / 10);
        current->speed = randomUnit() * leafSpeed[band].spread + leafSpeed[band].base;
        current->speed = -current->speed;
        current->speed *= 3;
        current->rotation.x = 1.5707964f;
        current->unusedAC = .02f;
        current->unusedB0 = .01f;
        current->unusedB4 = 0;
        current->unusedBC = 0;
        current->unusedC0 = .067f;
        current->unusedB8 = 0;
        current->spinFrames[0] = 0;
        current->spinFrames[1] = 0;
        current->spinFrames[2] = 0;
        current->spinFrames[3] = 0;
    }
    return current;
}
