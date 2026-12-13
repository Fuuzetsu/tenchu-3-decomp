#include "cut_quad.h"
#include "poison_effect.h"
#include "screen.h"
#include "send_effect.h"

Task *createPoison(ModelLighting *model, int duration)
{
    PoisonCloud *current;
    int i;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 91;
        event.option = effectModelId(model);
        event.value[3] = (short)duration;
        recordEffect(&event, 1);
    }
    current = (PoisonCloud *)createTask(updatePoison, 23000, sizeof(PoisonCloud), "Poizon");
    if (current) {
        current->alternate = drawPoison;
        current->group = 17;
        current->model = model;
        current->life = (short)(duration + 60);
        for (i = 0; i < 60; ++i) {
            current->angle[i] = 0;
            current->spin[i] = 0;
            current->phase[i] = 0;
        }
    }
    return current;
}

void stopPoison(PoisonCloud *cloud)
{
    cloud->life = 60;
}

void updatePoison(void *data)
{
    PoisonCloud *mist = (PoisonCloud *)data;
    Vec4 axis;
    int j;
    if ((stageSignals & EndStage) || !mist->life || (mist->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    enum { Lifetime = 60, Spread = 3, Growth = 4 };
#include "breath_particles.inl"
    drawPoison(mist);
    if (mist->life)
        --mist->life;
}

void drawPoison(void *data)
{
    PoisonCloud *current = (PoisonCloud *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderPoison(current, i);
}

void renderPoison(PoisonCloud *cloud, int screen)
{
    ApiMatrix camera, world;
    ApiVector4 point;
    TexturedPoint v[4];
    int i;
    effectView(screen, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    for (i = 0; i < 60; ++i) {
        if (!cloud->phase[i])
            continue;
        if (!cloud->timer[i])
            continue;
        world.rows[3].x = FLOAT_COMPONENT(cloud->position[i].x);
        world.rows[3].y = -cloud->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(cloud->position[i].z);
        float rx = cosine(cloud->angle[i]) * cloud->size[i];
        float ry = sine(cloud->angle[i]) * cloud->size[i];
        v[0].x = -rx;
        v[0].y = -ry;
        v[1].x = FLOAT_COMPONENT(ry);
        v[1].y = -rx;
        v[2].x = -ry;
        v[2].y = FLOAT_COMPONENT(rx);
        v[3].x = FLOAT_COMPONENT(rx);
        v[3].y = FLOAT_COMPONENT(ry);
        v[0].u = v[2].u = (cloud->tile[i] * 32 + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        if (i < 30)
            v[0].v = v[1].v = 160.5f / 256;
        else if (i < 45)
            v[0].v = v[1].v = 64.5f / 256;
        else
            v[0].v = v[1].v = 224.5f / 256;
        v[2].v = v[3].v = v[0].v + 31.0f / 256;
        if (i < 30)
            v[0].color = (unsigned(cloud->alpha[i]) << 24) | 0x104020;
        else if (i < 45)
            v[0].color = (unsigned(cloud->alpha[i]) << 24) | 0x101810;
        else
            v[0].color = (unsigned(cloud->alpha[i]) << 24) | 0x101810;
        v[1].color = v[2].color = v[3].color = v[0].color;
        point = ApiVector4(0, 0, 0, 1);
        QUEUE_EFFECT_QUAD(screen, world, camera, point, v, drawTextureQuad<BlendOne>, 6, continue);
    }
}
