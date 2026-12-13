#include "crystal.h"
#include "cut_quad.h"
#include "linkage.h"
#include "stage.h"

DATA_SECTION Vec4 crystalWindSites[3] = {
    {5453, -5882, -9675, 1},
    {5771, -5876, -9867, 1},
    {6525, -5617, -10447, 1}
};
DATA_SECTION Vec4 crystalWindMotion[3] = {
    {6, 10, 0, 0},
    {-6, 10, 0, 0},
    {0, 8, 8, 0}
};
DATA_SECTION float crystalWindWidth[3] = {26, 26, 26};
DATA_SECTION float crystalWindHeight[3] = {340, 340, 340};

CrystalWind *startCrystalWind()
{
    CrystalWind *current = (CrystalWind *)createTask(updateCrystalWind, 23000, sizeof(CrystalWind), "CWind");
    int i, j;
    if (current) {
        current->alternate = drawCrystalWind;
        current->group = 17;
        for (j = 0; j < 3; ++j) {
            for (i = 0; i < 16; ++i)
                current->phase[j][i] = 0;
        }
    }
    return current;
}

void updateCrystalWind(void *data)
{
    CrystalWind *current = (CrystalWind *)data;
    int i, j;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    for (j = 0; j < 3; ++j) {
        if (!positionIsActive(&crystalWindSites[j]))
            continue;
        for (i = 0; i < 16; ++i) {
#define SITES crystalWindSites
#define MOTION crystalWindMotion
#define HEIGHTS crystalWindHeight
#define WIDTHS crystalWindWidth
#define WIND_TILES
#include "wind_particles.inl"
        }
    }
    drawCrystalWind(data);
}

void drawCrystalWind(void *data)
{
    CrystalWind *current = (CrystalWind *)data;
    renderCrystalWind(current);
}

void renderCrystalWind(CrystalWind *effect)
{
    int wisps = 12;
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    v[1].x = 0;
    v[2].x = 0;
    v[0].y = 0;
    v[3].y = 0;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    for (int j = 0; j < 3; ++j) {
        if (!positionIsActive(&crystalWindSites[j]))
            continue;
        for (int i = 0; i < 16; ++i) {
            if (!effect->phase[j][i])
                continue;
            point = ApiVector4(0, 0, 0, 1);
            apiInverse(&world, 0, &view);
            world.rows[3].x = FLOAT_COMPONENT(effect->position[j][i].x);
            world.rows[3].y = -effect->position[j][i].y;
            world.rows[3].z = FLOAT_COMPONENT(effect->position[j][i].z);
            world.rows[3].w = 1;
            v[0].x = -effect->size[j][i];
            v[3].x = FLOAT_COMPONENT(effect->size[j][i]);
            v[1].y = -effect->size[j][i];
            v[2].y = FLOAT_COMPONENT(effect->size[j][i]);
            if (i < wisps) {
                v[0].u = v[2].u = 0.5f / 256;
                v[1].u = v[3].u = 63.5f / 256;
                v[0].v = v[1].v = 192.5f / 256;
                v[2].v = v[3].v = 255.5f / 256;
            } else {
                v[0].u = v[2].u = effect->tile[j][i] * 48.5f / 256;
                v[1].u = v[3].u = v[0].u + 47.0f / 256;
                v[0].v = v[1].v = 160.5f / 256;
                v[2].v = v[3].v = 207.5f / 256;
            }
            v[0].color = v[1].color = v[2].color = v[3].color =
                (unsigned(effect->alpha[j][i]) << 24) | 0x808080;
            SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 4);
        }
    }
}
