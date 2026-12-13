#include "gero.h"
#include "cut_quad.h"
#include "screen.h"
#include "wind.h"

void createOniMist(const Vec4 *position)
{
    OniMist *emitter;
    int i;
    emitter = (OniMist *)createTask(updateOniMist, 23000, sizeof(OniMist), "oniB2");
    if (emitter) {
        emitter->alternate = drawOniMist;
        emitter->group = 17;
        copyVector(&emitter->center, position);
        for (i = 0; i < 10; ++i) {
            emitter->delay[i] = randomBelow(40);
            emitter->phase[i] = 0;
        }
        emitter->life = 80;
    }
}

void updateOniMist(void *data)
{
    OniMist *emitter = (OniMist *)data;
    int i;
    Vec4 offset;
    if ((stageSignals & EndStage) || !emitter->life) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 10; ++i) {
        switch (emitter->phase[i]) {
        case 0:
            offset.x = -0.5f + randomUnit();
            offset.y = -0.3f + randomUnit();
            offset.z = -0.5f + randomUnit();
            offset.w = 0;
            addVector(&emitter->position[i], &emitter->center, &offset);
            copyVector(&emitter->velocity[i], &offset);
            emitter->size[i] = randomUnit() * 5;
            emitter->alpha[i] = 40;
            emitter->tile[i] = randomBelow(4);
            if (emitter->delay[i])
                --emitter->delay[i];
            else
                ++emitter->phase[i];
            break;
        case 1:
            if (emitter->velocity[i].y < -1)
                emitter->velocity[i].y += 0.1f;
            addVector(&emitter->position[i], &emitter->position[i], &emitter->velocity[i]);
            if (stageWind)
                addVector(&emitter->position[i], &emitter->position[i], &stageWind->velocity);
            emitter->size[i] += 0.5f;
            if (emitter->alpha[i] >= 1)
                emitter->alpha[i] -= 1;
            break;
        }
    }
    if (emitter->life)
        --emitter->life;
    drawOniMist(data);
}

void drawOniMist(void *data)
{
    OniMist *aura = (OniMist *)data;
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderOniMist(aura, screen);
}

void renderOniMist(OniMist *mist, int screen)
{
    ApiMatrix world, view;
    ApiVector4 point(0, 0, 0, 1);
    TexturedPoint v[4];
    int i;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 192.5f / 256;
    v[2].v = v[3].v = 223.5f / 256;
    for (i = 0; i < 10; ++i) {
        if (!mist->phase[i])
            continue;
        point = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(mist->position[i].x);
        world.rows[3].y = -mist->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(mist->position[i].z);
        v[0].x = -mist->size[i];
        v[0].y = -mist->size[i];
        v[1].x = FLOAT_COMPONENT(mist->size[i]);
        v[1].y = -mist->size[i];
        v[2].x = -mist->size[i];
        v[2].y = FLOAT_COMPONENT(mist->size[i]);
        v[3].x = FLOAT_COMPONENT(mist->size[i]);
        v[3].y = FLOAT_COMPONENT(mist->size[i]);
        v[0].u = v[2].u = (mist->tile[i] * 32.0f + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(mist->alpha[i]) << 24) | 0x703838;
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 6);
    }
}
