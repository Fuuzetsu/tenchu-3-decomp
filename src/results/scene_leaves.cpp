#include "scene_leaves.h"
#include "input.h"
#include "view.h"

Vec4 leafView;

// XYZ relative to the scene anchor, W is the horizontal speed per frame.
Vec4 vortexOffsets[4] = {
    {130, 70, 0, 0.8f}, {430, 70, -250, 2},
    {430, 70, -150, 0.9f}, {350, 70, -210, 1.1f}
};

LeafVortex *createLeafVortex(const Vec4 *target, unsigned char *finished, int index)
{
    LeafVortex *current = (LeafVortex *)createTask(updateLeafVortex, 16, sizeof(LeafVortex), "tumuji");
    if (current) {
        current->vortex.step = 0;
        current->vortex.index = (short)index;
        current->position.x = target->x + vortexOffsets[index].x;
        current->position.y = target->y + vortexOffsets[index].y;
        current->position.z = target->z + vortexOffsets[index].z;
        current->position.w = 1;
        current->speed = vortexOffsets[index].w;
        current->finished = finished;
        current->closing = 0;
    }
    return current;
}

void updateLeafVortex(void *data)
{
    LeafVortex *current = (LeafVortex *)data;
    Camera *cam = primaryCamera;
    unsigned input = pressedButtons[0];
    int leaf;
    (void)input;
    subtractVector(&leafView, &cam->target, &cam->eye);
    switch (current->vortex.step) {
    case 0:
        for (leaf = 0; leaf < 80; ++leaf)
            createSceneLeaf(current, 5);
        current->rotation.x = 0;
        current->rotation.y = 0;
        current->rotation.z = 0;
        current->rotation.w = 0;
        ++current->vortex.step;
        break;
    case 1:
        current->position.x -= current->speed;
        if (current->closing) {
            current->vortex.step = 99;
            break;
        }
        current->closing = *current->finished;
        rotateZYX(&current->transform, &identity, &current->rotation);
        translateMatrix(&current->transform, &current->transform, &current->position);
        break;
    case 99:
        destroyTask(current);
        break;
    }
}

LeafFall *createLeafFall(const Vec4 *target, unsigned char *finished)
{
    LeafFall *current = (LeafFall *)createTask(updateLeafFall, 16, sizeof(LeafFall), "kareha");
    if (current) {
        current->step = 0;
        current->position.x = target->x;
        current->position.y = FLOAT_COMPONENT(target->y);
        current->position.z = FLOAT_COMPONENT(target->z);
        current->position.w = FLOAT_COMPONENT(target->w);
        current->finished = finished;
        current->closing = 0;
    }
    return current;
}

void updateLeafFall(void *data)
{
    LeafFall *current = (LeafFall *)data;
    int i;
    switch (current->step) {
    case 0:
        current->frames = 0;
        current->closing = 0;
        for (i = 0; i < 100; ++i)
            createSceneLeaf(current, 1);
        ++current->step;
        // Fall through. The first tick also spawns a high leaf.
    case 1:
        if (current->closing) {
            current->step = 99;
            break;
        }
        current->closing = *current->finished;
        --current->frames;
        if (current->frames < 0) {
            current->frames = 3;
            createSceneLeaf(current, 0);
            if (randomBelow(10) < 6)
                createSceneLeaf(current, 2);
        }
        break;
    case 99:
        destroyTask(current);
        break;
    }
}
