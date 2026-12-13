#include "effect_render.h"
#include "effect_vertices.h"
#include "flying_effects.h"
#include "screen.h"
#include "stage.h"

FlyEffect *createFly(ModelLighting *model)
{
    FlyEffect *bug = (FlyEffect *)createTask(updateFly, 23000, sizeof(FlyEffect), "Fly");
    if (bug) {
        bug->alternate = drawFly;
        bug->group = 17;
        bug->source = model;
        bug->stop = 0;
        bug->phase = 0;
    }
    return bug;
}

void updateFly(void *task)
{
    FlyEffect *bug = (FlyEffect *)task;
    Vec4 delta;
    if ((stageSignals & EndStage) || bug->stop || (bug->source->renderFlags & 0x400)) {
        destroyTask((Task *)task);
        return;
    }
    switch (bug->phase) {
    case 0:
        jointPosition(&bug->target, bug->source, 20);
        copyVector(&bug->center, &bug->target);
        bug->angle = 0;
        bug->turn = 0;
        bug->rise = 0;
        bug->position.x = cosine(bug->angle) * 50.0f;
        bug->position.y = bug->target.y;
        bug->position.z = sine(bug->angle) * 50.0f;
        bug->position.w = 1;
        bug->frame = 0;
        ++bug->phase;
        break;
    case 1:
        jointPosition(&bug->target, bug->source, 20);
        subtractVector(&delta, &bug->target, &bug->center);
        normalizedVector(&delta, &delta);
        scaleXYZ(&delta, &delta, 5);
        addVector(&bug->center, &bug->center, &delta);
        bug->turn += (randomUnit() + -0.5f) * 0.02f;
        if (bug->turn > 0.15f)
            bug->turn -= 0.01f;
        if (bug->turn < -0.15f)
            bug->turn += 0.01f;
        bug->angle = wrapAngle(bug->angle + bug->turn);
        bug->position.x = bug->center.x + cosine(bug->angle) * 100;
        bug->position.z = bug->center.z + sine(bug->angle) * 100;
        bug->rise += randomUnit() + -0.5f;
        if (bug->position.y > bug->target.y + 20)
            bug->rise = -0.5f;
        else if (bug->position.y < bug->target.y - 40)
            bug->rise = 0.5f;
        bug->position.y += bug->rise;
        if (++bug->frame > 1)
            bug->frame = 0;
        drawFly(task);
    }
}

void drawFly(void *task)
{
    FlyEffect *bug = (FlyEffect *)task;
    int total = 1;
    ApiMatrix view, world;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    if (gameFlags & SplitScreen)
        total = 2;
    v[0].x = -6;
    v[0].y = -6;
    v[1].x = 6;
    v[1].y = -6;
    v[2].x = -6;
    v[2].y = 6;
    v[3].x = 6;
    v[3].y = 6;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = (bug->frame * 16 + 0.5f) / 256.0f;
    v[1].u = v[3].u = v[0].u + 15.0f / 256.0f;
    v[0].v = v[1].v = 0.5f / 256.0f;
    v[2].v = v[3].v = 15.5f / 256.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x80808080;
    for (i = 0; i < total; ++i) {
        center = ApiVector4(0, 0, 0, 1);
        effectView(i, &view);
        apiInverse(&world, 0, &view);
        world.rows[3].x = FLOAT_COMPONENT(bug->position.x);
        world.rows[3].y = -bug->position.y;
        world.rows[3].z = FLOAT_COMPONENT(bug->position.z);
        world.rows[3].w = 1;
        apiTransform4(&center, &center, &world);
        apiTransform4(&center, &center, &view);
        if (rejectEffect(i, center))
            continue;
        beginEffect(i);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        appendEffectFloat(center.z);
        appendEffectWord(4);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
