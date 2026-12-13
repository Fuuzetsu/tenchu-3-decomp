#include "crystal.h"
#include "linkage.h"
#include "stage.h"
#include "view.h"

DATA_SECTION Vec4 crystalSites[30] = {
    {7889, -6070, -7381, 1},
    {7922, -6098, -7471, 1},
    {7938, -6086, -7295, 1},
    {6270, -5096, -7815, 1},
    {6213, -5096, -8031, 1},
    {4987, -5096, -8025, 1},
    {5108, -5096, -8084, 1},
    {4985, -5096, -8069, 1},
    {7168, -5639, -10547, 1},
    {7166, -5656, -10628, 1},
    {4902, -5690, -10654, 1},
    {4070, -5565, -9361, 1},
    {3948, -5527, -9432, 1},
    {3668, -5485, -9839, 1},
    {5037, -5627, -15660, 1},
    {4463, -5582, -15739, 1},
    {4278, -5399, -15696, 1},
    {4232, -5395, -14943, 1},
    {4128, -5398, -14930, 1},
    {3292, -5421, -15678, 1},
    {3993, -5680, -15809, 1},
    {3349, -5397, -16443, 1},
    {2298, -6035, -16374, 1},
    {2292, -6035, -16508, 1},
    {2505, -5985, -16619, 1},
    {2515, -5991, -16499, 1},
    {2500, -5997, -16363, 1},
    {2500, -6003, -16269, 1},
    {2500, -5993, -16054, 1},
    {2346, -5993, -15974, 1}
};

Crystals *startCrystals()
{
    Crystals *current = (Crystals *)createTask(updateCrystals, 23000, sizeof(Crystals), "Crystal");
    int i, j;
    if (current) {
        current->alternate = drawCrystals;
        current->group = 17;
        for (i = 0; i < 30; ++i) {
            copyVector(&current->center[i], &crystalSites[i]);
            for (j = 0; j < 1; ++j)
                current->phase[i][j] = 0;
        }
    }
    return current;
}

void updateCrystals(void *data)
{
    Crystals *current = (Crystals *)data;
    int i;
    Vec4 drift;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 30; ++i) {
        if (distanceSquared(&current->center[i], &primaryCamera->eye) > 9000000)
            continue;
        if (!positionIsActive(&current->center[i]))
            continue;
        for (int j = 0; j < 1; ++j) {
            switch (current->phase[i][j]) {
            case 0:
                drift.x = (randomUnit() + -0.5f) * 120;
                drift.y = (randomUnit() + -0.5f) * 120;
                drift.z = (randomUnit() + -0.5f) * 120;
                drift.w = 0;
                addVector(&current->position[i][j], &current->center[i], &drift);
#define PULSE(field) current->field[i][j]
#include "crystal_start.inl"
                break;
#include "crystal_pulse.inl"
            }
        }
    }
    drawCrystals(data);
}

void drawCrystals(void *data)
{
    Crystals *current = (Crystals *)data;
    renderCrystals(current);
}
