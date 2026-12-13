#include "cut_quad.h"
#include "foliage.h"
#include "linkage.h"
#include "stage.h"

DATA_SECTION Vec4 stage6WindSites[10] = {
    {2023, -5228, -3357, 1},
    {3627, -5228, -3357, 1},
    {4209, -5298, -3357, 1},
    {4209, -5298, -605, 1},
    {3632, -5233, -605, 1},
    {2031, -5227, -605, 1},
    {4526, -5299, -880, 1},
    {4526, -5231, -1434, 1},
    {4526, -5231, -2541, 1},
    {4526, -5300, -3087, 1}
};
DATA_SECTION Vec4 stage6WindMotion[10] = {
    {0, 6, 10, 0}, {0, 6, 10, 0}, {0, 6, 10, 0},
    {0, 6, -10, 0}, {0, 6, -10, 0}, {0, 6, -10, 0},
    {-10, 6, 0, 0}, {-10, 6, 0, 0}, {-10, 6, 0, 0}, {-10, 6, 0, 0}
};
DATA_SECTION float stage6WindWidth[10] = {413, 413, 470, 470, 413, 413, 470, 413, 413, 470};
DATA_SECTION float stage6WindHeight[10] = {142, 142, 298, 298, 142, 142, 298, 142, 142, 298};

Stage6Wind *startStage6Wind()
{
    Stage6Wind *current = (Stage6Wind *)createTask(updateStage6Wind, 23000, sizeof(Stage6Wind), "WWind");
    int i, j;
    if (current) {
        current->alternate = drawStage6Wind;
        current->group = 17;
        for (j = 0; j < 10; ++j) {
            for (i = 0; i < 16; ++i)
                current->phase[j][i] = 0;
        }
    }
    return current;
}

void updateStage6Wind(void *data)
{
    Stage6Wind *current = (Stage6Wind *)data;
    int i, j;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    for (j = 0; j < 10; ++j) {
        for (i = 0; i < 16; ++i) {
#define SITES stage6WindSites
#define MOTION stage6WindMotion
#define HEIGHTS stage6WindHeight
#define WIDTHS stage6WindWidth
#include "wind_particles.inl"
        }
    }
    drawStage6Wind(data);
}

void drawStage6Wind(void *data)
{
    Stage6Wind *current = (Stage6Wind *)data;
    renderStage6Wind(current);
}

void renderStage6Wind(Stage6Wind *effect)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].y = v[1].x = v[2].x = v[3].y = 0;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 0.5f / 256;
    v[1].u = v[3].u = 63.5f / 256;
    v[0].v = v[1].v = 192.5f / 256;
    v[2].v = v[3].v = 255.5f / 256;
    for (int j = 0; j < 10; ++j) {
        if (!positionIsActive(&effect->position[j][0]))
            continue;
        for (int i = 0; i < 16; ++i) {
            if (!effect->phase[j][i])
                continue;
            world.rows[3].x = FLOAT_COMPONENT(effect->position[j][i].x);
            world.rows[3].y = -effect->position[j][i].y;
            world.rows[3].z = FLOAT_COMPONENT(effect->position[j][i].z);
            v[0].x = -effect->size[j][i];
            v[1].y = -effect->size[j][i];
            v[2].y = FLOAT_COMPONENT(effect->size[j][i]);
            v[3].x = FLOAT_COMPONENT(effect->size[j][i]);
            v[0].color = v[1].color = v[2].color = v[3].color =
                (unsigned(effect->alpha[j][i] / 2) << 24) | 0x808080;
            point = ApiVector4(0, 0, 0, 1);
            SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 4);
        }
    }
}
