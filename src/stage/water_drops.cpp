#include "crystal.h"
#include "cut_quad.h"
#include "linkage.h"
#include "stage.h"
#include "view.h"

DATA_SECTION Vec4 waterDropSites[45] = {
    {4907, -5061, -13383, 1},
    {5665, -5052, -13235, 1},
    {5771, -5643, -14289, 1},
    {6511, -5637, -14487, 1},
    {6590, -5650, -15205, 1},
    {6242, -5647, -15526, 1},
    {6219, -5652, -9436, 1},
    {4683, -5044, -9131, 1},
    {5258, -5053, -9542, 1},
    {4067, -5427, -9733, 1},
    {6284, -5260, -11038, 1},
    {4901, -5260, -11070, 1},
    {5934, -5261, -11114, 1},
    {5780, -5193, -11635, 1},
    {7184, -5654, -8845, 1},
    {7071, -5632, -8271, 1},
    {7015, -5407, -7687, 1},
    {3803, -4752, -8205, 1},
    {4574, -4880, -7534, 1},
    {5948, -5805, -7385, 1},
    {5671, -5067, -7979, 1},
    {8577, -6076, -8460, 1},
    {10310, -3702, -9741, 1},
    {10171, -3707, -10080, 1},
    {8852, -5650, -9606, 1},
    {7264, -4901, -11370, 1},
    {7995, -4909, -11488, 1},
    {8777, -4760, -11090, 1},
    {12818, -3170, -8919, 1},
    {12905, -3176, -8278, 1},
    {13926, -2860, -7926, 1},
    {14985, -3140, -7797, 1},
    {14726, -2887, -8659, 1},
    {14815, -3231, -9028, 1},
    {14681, -3168, -10078, 1},
    {13571, -3096, -9750, 1},
    {13974, -3084, -10608, 1},
    {13308, -3012, -10971, 1},
    {13872, -2985, -11344, 1},
    {13590, -3031, -11931, 1},
    {13117, -2985, -11782, 1},
    {11881, -3569, -6420, 1},
    {11169, -3569, -7342, 1},
    {11128, -3569, -6427, 1},
    {11777, -3569, -7007, 1}
};

DATA_SECTION float waterDropHeights[45] = {
    1023, 1032, 450, 456, 446, 449, 479, 497, 476,
    445, 484, 545, 624, 430, 514, 474, 447, 643,
    642, 493, 1181, 455, 406, 470, 1192, 539, 394,
    429, 798, 973, 808, 545, 779, 415, 531, 507,
    504, 556, 631, 901, 902, 2191, 2088, 2349, 2349
};

WaterDrops *startWaterDrops()
{
    WaterDrops *current = (WaterDrops *)createTask(updateWaterDrops, 23000, sizeof(WaterDrops), "WDrop");
    int i, j;
    if (current) {
        current->alternate = drawWaterDrops;
        current->group = 17;
        current->sites = waterDropSites;
        current->heights = waterDropHeights;
        for (i = 0; i < 45; ++i) {
            copyVector(&current->base[i], &current->sites[i]);
            current->height[i] = current->heights[i];
            current->active[i] = 0;
        }
        for (i = 0; i < 45; ++i) {
            for (j = 0; j < 20; ++j)
                current->columns[i].phase[j] = 0;
        }
    }
    return current;
}

void updateWaterDrops(void *data)
{
    WaterDrops *current = (WaterDrops *)data;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 45; ++i) {
        if (distanceXYZ(&primaryCamera->target, &current->base[i]) < 3000)
            current->active[i] = 1;
        else
            current->active[i] = 0;
        if (current->active[i])
            updateWaterColumn(current, &current->columns[i], i);
    }
    drawWaterDrops(data);
}

void drawWaterDrops(void *data)
{
    WaterDrops *current = (WaterDrops *)data;
    int i;
    for (i = 0; i < 45; ++i) {
        if (current->active[i])
            drawWaterColumn(current, &current->columns[i], i);
    }
}

void updateWaterColumn(WaterDrops *effect, WaterColumn *column, int site)
{
    int i;
    Vec4 drift;
    enum { falling = 14 };
    for (i = 0; i < 20; ++i) {
        switch (column->phase[i]) {
        case 0:
            drift.x = (randomUnit() + -0.5f) * 10;
            drift.y = (randomUnit() + -0.5f) * 10;
            drift.z = (randomUnit() + -0.5f) * 10;
            drift.w = 0;
            addVector(&column->position[i], &effect->base[site], &drift);
            if (i < falling)
                column->position[i].y -= effect->height[site];
            if (i < falling) {
                column->velocity[i].x = 0;
                column->velocity[i].y = 2;
                column->velocity[i].z = 0;
                column->velocity[i].w = 0;
            } else {
                column->velocity[i].x = (randomUnit() + -0.5f) * 2.5f;
                column->velocity[i].y = randomUnit() + -2.0f;
                column->velocity[i].z = (randomUnit() + -0.5f) * 2.5f;
                column->velocity[i].w = 0;
            }
            if (i < falling)
                column->size[i] = randomUnit() * 5 + 5;
            else
                column->size[i] = randomUnit() * 10 + 10;
            column->tile[i] = (short)randomBelow(4);
            if (i < falling)
                column->timer[i] = (short)(randomBelow(truncateFloat(effect->height[site] * 0.1f)) +
                                            truncateFloat(effect->height[site] * 0.1f));
            else
                column->timer[i] = (short)(randomBelow(40) + 60);
            if (i < falling)
                column->alpha[i] = 68;
            else
                column->alpha[i] = (unsigned char)(column->timer[i] * 2);
            ++column->phase[i];
            break;
        case 1:
            if (column->velocity[i].y < 9.6f)
                column->velocity[i].y += 0.1f;
            addVector(&column->position[i], &column->position[i], &column->velocity[i]);
            if (column->position[i].y > effect->base[site].y)
                column->phase[i] = 0;
            if (i >= falling && !(column->timer[i] % 10) && column->tile[i] < 3)
                ++column->tile[i];
            if (i < falling)
                column->size[i] += 0.1f;
            else
                column->size[i] += 0.5f;
            if (i >= falling)
                column->alpha[i] = (unsigned char)column->timer[i];
            if (column->timer[i])
                --column->timer[i];
            else
                column->phase[i] = 0;
        }
    }
}

void drawWaterColumn(WaterDrops *effect, WaterColumn *column, int site)
{
    renderWaterColumn(effect, column, site);
}

void renderWaterColumn(WaterDrops *effect, WaterColumn *column, int site)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    v[0].v = v[1].v = 160.5f / 256;
    v[2].v = v[3].v = 207.5f / 256;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    effectView(0, &view);
    for (int i = 0; i < 20; ++i) {
        point = ApiVector4(0, 0, 0, 1);
        apiInverse(&world, 0, &view);
        world.rows[3].x = FLOAT_COMPONENT(column->position[i].x);
        world.rows[3].y = -column->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(column->position[i].z);
        world.rows[3].w = 1;
        v[0].x = v[2].x = -column->size[i];
        v[1].x = v[3].x = FLOAT_COMPONENT(column->size[i]);
        v[0].y = v[1].y = -column->size[i];
        v[2].y = v[3].y = FLOAT_COMPONENT(column->size[i]);
        v[0].u = v[2].u = (column->tile[i] * 48 + 64.5f) / 256;
        v[1].u = v[3].u = v[0].u + 47.5f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(column->alpha[i]) << 24) | 0x808080;
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 4);
    }
}
