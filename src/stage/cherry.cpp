#include "foliage.h"
#include "stage.h"
#include "stage_ripple.h"
#include "view.h"

CherryPetals *startCherryPetals()
{
    CherryPetals *current = (CherryPetals *)createTask(updateCherryPetals, 23000, sizeof(CherryPetals), "Cherry");
    int i;
    Vec4 drift;
    current->alternate = drawCherryPetals;
    current->group = 17;
    subtractVector(&drift, &primaryCamera->target, &primaryCamera->eye);
    normalizedVector(&drift, &drift);
    scaleXYZ(&drift, &drift, 300);
    addVector(&current->center, &primaryCamera->eye, &drift);
    for (i = 0; i < 20; ++i) {
        current->position[i].x = current->center.x + (randomUnit() + -0.5f) * 1000;
        current->position[i].z = current->center.z + (randomUnit() + -0.5f) * 1000;
        current->position[i].y = current->center.y - randomUnit() * 500;
        current->position[i].w = 1;
        current->rotation[i].x = current->rotation[i].y = current->rotation[i].z = current->rotation[i].w = 0;
        current->spin[i].x = current->spin[i].y = current->spin[i].z = current->spin[i].w = 0;
    }
    return current;
}

void updateCherryPetals(void *data)
{
    CherryPetals *petals = (CherryPetals *)data;
    float alpha;
    int index;
    Vec4 offset;
    float radius;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    subtractVector(&offset, &primaryCamera->target, &primaryCamera->eye);
    normalizedVector(&offset, &offset);
    scaleXYZ(&offset, &offset, 300);
    addVector(&petals->center, &primaryCamera->eye, &offset);
    for (index = 0; index < 20; ++index) {
        radius = distanceXZ(&petals->center, &petals->position[index]);
        if (petals->position[index].x >= 5541 && petals->position[index].x < 6510 &&
            petals->position[index].z >= -2782 && petals->position[index].z < -1824 &&
            petals->position[index].y >= -1020) {
            petals->position[index].y = -1020;
            if (petals->alpha[index] == 119)
                createStageRipple(&petals->position[index]);
            if (petals->alpha[index])
                petals->alpha[index] -= 1;
        } else {
            if (stageWind)
                addVector(&petals->position[index], &petals->position[index], &stageWind->velocity);
            petals->position[index].x += randomUnit() + -0.5f;
            petals->position[index].y += randomUnit();
            petals->position[index].z += randomUnit() + -0.5f;
            petals->spin[index].x = (randomUnit() + -0.5f) * 0.5f;
            petals->spin[index].y = (randomUnit() + -0.5f) * 0.5f;
            petals->spin[index].z = (randomUnit() + -0.5f) * 0.5f;
            petals->rotation[index].x = wrapAngle(petals->rotation[index].x + petals->spin[index].x);
            petals->rotation[index].y = wrapAngle(petals->rotation[index].y + petals->spin[index].y);
            petals->rotation[index].z = wrapAngle(petals->rotation[index].z + petals->spin[index].z);
            alpha = (700 - radius) / 350;
            if (alpha > 200)
                alpha = 200;
            if (alpha < 64)
                alpha = 64;
            petals->alpha[index] = (unsigned char)(truncateFloat(alpha) + 55);
        }
        if (!(petals->position[index].x > 0 && petals->position[index].x < 1750 &&
              petals->position[index].z > -10500 && petals->position[index].z < -7000 &&
              petals->position[index].y > -1000) &&
            !(petals->position[index].x > 4500 && petals->position[index].x < 7000 &&
              petals->position[index].z > -3500 && petals->position[index].z < -1100 &&
              petals->position[index].y > -2000 && petals->position[index].y < -1000))
            petals->alpha[index] = 0;
        if (radius > 700 || petals->position[index].x - petals->center.x > 500 || !petals->alpha[index]) {
            petals->position[index].x = petals->center.x + (randomUnit() + -0.5f) * 800;
            petals->position[index].z = petals->center.z + (randomUnit() + -0.5f) * 800;
            petals->position[index].y = petals->center.y - (randomUnit() * 300 + 200);
        }
    }
    drawCherryPetals(data);
}

void drawCherryPetals(void *data)
{
    CherryPetals *current = (CherryPetals *)data;
    renderCherryPetals(current);
}
