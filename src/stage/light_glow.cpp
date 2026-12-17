#include "effect_render.h"
#include "effect_vertices.h"
#include "linkage.h"
#include "screen.h"
#include "stage.h"
#include "stage_lights.h"
#include "view.h"

DATA_SECTION short stageLightCounts[3] = {4, 1, 19};
DATA_SECTION Vec4 stageLightSites[36] = {
    // Area 1
    {2572, -1638, -9550, 1},
    {1789, -1666, -9809, 1},
    {2246, -1638, -8800, 1},
    {2699, -1697, -8134, 1},
    // Areas 2 and 5
    {7216, -1959, -1101, 1},
    // Other areas
    {10416, -537, -5120, 1},
    {10914.2f, -537, -5319, 1},
    {12346.2f, -238, -5552, 1},
    {11399.2f, -293, -5199, 1},
    {11400.2f, -293, -5999, 1},
    {10800.2f, -293, -6499, 1},
    {10800.2f, -293, -7299, 1},
    {11200.2f, -293, -6800, 1},
    {11936, -567, -6350, 1},
    {11936, -567, -6450, 1},
    {11936, -567, -6550, 1},
    {11936, -567, -6650, 1},
    {11936, -567, -6750, 1},
    {11936, -567, -6850, 1},
    {11936, -567, -6950, 1},
    {11936, -567, -7050, 1},
    {11936, -567, -7150, 1},
    {11860, -268, -6848, 1},
    {13051, -537, -4500, 1},
    // Beyond the three active groups
    {2724, -366, -2272, 1},
    {4312, -666, -5240, 1},
    {2851, -490, -4060, 1},
    {2552, -445, -3650, 1},
    {3442, -445, -3650, 1},
    {3452, -445, -3150, 1},
    {2552, -445, -3150, 1},
    {4302, -734, -3800, 1},
    {2252, -445, -2750, 1},
    {3640, -445, -2650, 1},
    {1544, -567, -4700, 1},
    {1041, -420, -1200, 1},
};

StageLights *startStageLights()
{
    StageLights *current;
    if (currentStage == 0)
        return 0;
    current = (StageLights *)createTask(updateStageLights, 23000, sizeof(StageLights), "LIGHTY");
    if (current) {
        current->alternate = updateStageLights;
        current->group = 17;
        current->sites = stageLightSites;
        current->radius = 170;
        current->frame = 0;
    }
    return current;
}

void updateStageLights(void *data)
{
    short offset;
    float distance;
    short num;
    int i;
    StageLights *current = (StageLights *)data;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    switch (lookupArea(&primaryCamera->eye, 1)) {
    case 1:
        offset = 0;
        num = stageLightCounts[0];
        break;
    case 2:
    case 5:
        offset = 4;
        num = stageLightCounts[1];
        break;
    default:
        offset = 5;
        num = stageLightCounts[2];
    }
    current->frame = (current->frame + 1) & 7;
    for (i = 0; i < num; ++i) {
        distance = distanceXYZ(&current->sites[offset + i], &primaryCamera->target);
        if (distance > 2000)
            continue;
        if (distanceXZ(&current->sites[offset + i], &primaryCamera->eye) <
            distanceY(&current->sites[offset + i], &primaryCamera->eye))
            continue;
        if (playerActors[0]->stagePosition.x > 11930 && playerActors[0]->stagePosition.y < -400 &&
            playerActors[0]->stagePosition.z < -6250 && primaryCamera->eye.x > 11930)
            continue;
        current->alpha[i] = (unsigned char)truncateFloat((2000 - distance) / 2000 * 27);
        if (current->frame > 3)
            current->alpha[i] = (unsigned char)(current->alpha[i] * 9 / 10);
        if (current->alpha[i])
            drawStageLight((StageLights *)data, i, offset);
    }
}

void drawStageLight(StageLights *lights, int index, short first)
{
    int views = 1;
    ApiMatrix view, world;
    ApiVector4 point, position;
    int screen;
    TexturedPoint v[4];
    if (gameFlags & SplitScreen)
        views = 2;
    for (screen = 0; screen < views; ++screen) {
        point = ApiVector4(0, 0, 0, 1);
        effectView(screen, &view);
        apiInverse(&world, 0, &view);
        world.rows[3].w = 1;

        // Bring the glow 60 units toward this view's camera.
        effectCameraPosition(screen, &position);
        position.x -= lights->sites[first + index].x;
        position.y -= lights->sites[first + index].y;
        position.z -= lights->sites[first + index].z;
        apiNormalize4(&position, &position);
        apiScale4(&position, &position, 60);
        position.x += lights->sites[first + index].x;
        position.y += lights->sites[first + index].y;
        position.z += lights->sites[first + index].z;
        world.rows[3].x = FLOAT_COMPONENT(position.x);
        world.rows[3].y = -position.y;
        world.rows[3].z = FLOAT_COMPONENT(position.z);

        v[0].x = -lights->radius;
        v[1].x = 0;
        v[2].x = 0;
        v[3].x = FLOAT_COMPONENT(lights->radius);
        v[0].y = 0;
        v[1].y = -lights->radius;
        v[2].y = FLOAT_COMPONENT(lights->radius);
        v[3].y = 0;
        v[0].u = v[2].u = 160.5f / 256;
        v[1].u = v[3].u = 191.5f / 256;
        v[0].v = v[1].v = 96.5f / 256;
        v[2].v = v[3].v = 127.5f / 256;
        v[0].z = v[1].z = v[2].z = v[3].z = 0;

        // The second tile replaces all four UV pairs before submission.
        v[0].u = v[1].u = 0.5f / 256;
        v[2].u = v[3].u = 63.5f / 256;
        v[0].v = v[2].v = 128.5f / 256;
        v[1].v = v[3].v = 191.5f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(lights->alpha[index]) << 24) | 0xe0bc44;

        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        if (rejectEffect(screen, point))
            continue;
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(point.z);
        appendEffectWord(4);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
