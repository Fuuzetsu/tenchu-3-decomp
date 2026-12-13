#include "cut_quad.h"
#include "mission_event.h"
#include "water_billboard.h"
#include "water_pillar.h"

Task *attachWaterfallSpray(ModelLighting *model)
{
    FootEmitter *current = (FootEmitter *)createTask(updateFootEmitter, 23000, sizeof(FootEmitter), "Sbk26");
    if (current) {
        current->group = 17;
        current->model = model;
        current->delay[0] = 4;
        current->delay[1] = 4;
    }
    return current;
}

void updateFootEmitter(void *data)
{
    FootEmitter *current = (FootEmitter *)data;
    int i;
    if ((stageSignals & EndStage) || (current->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    if (missionFlags & SceneRunning)
        return;
    for (i = 0; i < 2; ++i) {
        if (current->delay[i]) {
            --current->delay[i];
        } else {
            current->delay[i] = 4;
            if (i == 0)
                jointPosition(&current->feet[i], current->model, 23);
            else
                jointPosition(&current->feet[i], current->model, 28);
            if (current->feet[i].y >= -150) {
                current->feet[i].y = -70;
                createStage26FootSplash(&current->feet[i]);
            } else {
                current->delay[i] = 2;
            }
        }
    }
}

Task *startStage26Spray(ModelLighting *model, int cut)
{
    Stage26Spray *current = (Stage26Spray *)createTask(updateStage26Spray, 23001, sizeof(Stage26Spray), "Sbk26");
    int i;
    if (current) {
        current->alternate = drawStage26Spray;
        current->group = 17;
        current->model = model;
        current->cut = (short)cut;
        for (i = 0; i < 20; ++i)
            current->phase[i] = 0;
        current->life = 150;
    }
    return current;
}

void updateStage26Spray(void *data)
{
    Stage26Spray *current = (Stage26Spray *)data;
    int i;
    // The original sets life at creation but never decrements it here.
    if ((stageSignals & EndStage) || current->cut != eventCut || !current->life ||
        (current->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    jointPosition(&current->feet[0], current->model, 23);
    jointPosition(&current->feet[1], current->model, 28);
    for (i = 0; i < 20; ++i) {
        switch (current->phase[i]) {
        case 0:
            if (i < 10)
                copyVector(&current->position[i], &current->feet[0]);
            else
                copyVector(&current->position[i], &current->feet[1]);
            current->position[i].x += (randomUnit() + -0.5f) * 20;
            current->position[i].y += (randomUnit() + -0.5f) * 20;
            current->position[i].z += (randomUnit() + -0.5f) * 20;
            current->velocity[i].x = (randomUnit() + -0.5f) * 2;
            current->velocity[i].y = -randomUnit() * 2;
            current->velocity[i].z = -randomUnit() * 2 - 2;
            current->velocity[i].w = 0;
            current->size[i] = randomUnit() * 10 + 20;
            current->tile[i] = (short)randomBelow(4);
            current->timer[i] = (short)randomBelow(20);
            current->alpha[i] = (unsigned char)(current->timer[i] * 3);
            ++current->phase[i];
            break;
        case 1:
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            current->size[i] += 2;
            if (!(current->timer[i] % 5) && current->tile[i] < 3)
                ++current->tile[i];
            if (current->timer[i])
                --current->timer[i];
            else
                current->phase[i] = 0;
            current->alpha[i] = (unsigned char)(current->timer[i] * 3);
        }
    }
    drawStage26Spray(data);
}

void drawStage26Spray(void *data)
{
    Stage26Spray *current = (Stage26Spray *)data;
    renderStage26Spray(current);
}

void renderStage26Spray(Stage26Spray *effect)
{
    ApiMatrix view, world;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 0.5f / 256;
    v[1].u = v[3].u = 63.5f / 256;
    v[0].v = v[1].v = 128.5f / 256;
    v[2].v = v[3].v = 191.5f / 256;
    for (int i = 0; i < 20; ++i) {
        if (!effect->phase[i])
            continue;
        if (!effect->timer[i])
            continue;
        FALL_BILLBOARD(effect);
        FALL_SQUARE(effect);
        float alpha = effect->alpha[i] * 2.0f;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned((unsigned char)alpha) << 24) | 0x786666;
        point = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 4);
    }
}

Task *startStage26Fall(ModelLighting *model, int cut)
{
    Stage26Fall *current = (Stage26Fall *)createTask(updateStage26Fall, 23000, sizeof(Stage26Fall), "fai26");
    int i;
    if (current) {
        current->alternate = drawStage26Fall;
        current->group = 17;
        current->model = model;
        for (i = 0; i < 32; ++i)
            current->phase[i] = 0;
        current->cut = (short)cut;
    }
    return current;
}

void updateStage26Fall(void *data)
{
    short bone;
    Stage26Fall *fall = (Stage26Fall *)data;
    int slot;
    Vec4 delta;
    if ((stageSignals & EndStage) || fall->cut + 4 < eventCut || (fall->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    for (slot = 0; slot < 32; ++slot) {
        switch (fall->phase[slot]) {
        case 0:
            bone = (short)(randomBelow(22) + 8);
            jointPosition(&fall->position[slot], fall->model, bone);
            delta.x = (randomUnit() + -0.5f) * 20;
            delta.y = (randomUnit() + -0.5f) * 20 + 5;
            delta.z = (randomUnit() + -0.5f) * 20;
            delta.w = 0;
            addVector(&fall->position[slot], &fall->position[slot], &delta);
            scaleXYZ(&fall->velocity[slot], &delta, 0.1f);
            fall->size[slot] = randomUnit() * 20 + 20;
            fall->tile[slot] = (short)randomBelow(4);
            fall->timer[slot] = (short)randomBelow(30);
            ++fall->phase[slot];
            break;
        case 1:
            addVector(&fall->position[slot], &fall->position[slot], &fall->velocity[slot]);
            fall->size[slot] += 2;
            if (!(fall->timer[slot] % 7) && fall->tile[slot] < 3)
                ++fall->tile[slot];
            fall->alpha[slot] = (unsigned char)(fall->timer[slot] * 2);
            if (fall->timer[slot])
                --fall->timer[slot];
            else
                fall->phase[slot] = 0;
        }
    }
    drawStage26Fall(data);
}

void drawStage26Fall(void *data)
{
    Stage26Fall *current = (Stage26Fall *)data;
    renderStage26Fall(current);
}

void renderStage26Fall(Stage26Fall *effect)
{
    ApiMatrix view, world;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 160.5f / 256;
    v[2].v = v[3].v = 207.5f / 256;
    // The simulation updates 32 particles, but only the first 20 are drawn.
    for (int i = 0; i < 20; ++i) {
        if (!effect->phase[i])
            continue;
        if (!effect->timer[i])
            continue;
        FALL_BILLBOARD(effect);
        FALL_SQUARE(effect);
        v[0].u = v[2].u = (effect->tile[i] * 48 + 64.5f) / 256;
        v[1].u = v[3].u = v[0].u + 47.0f / 256;
        float alpha = effect->alpha[i] * 2.0f;
        if (alpha > 255)
            alpha = 255;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned((unsigned char)alpha) << 24) | 0x786666;
        point = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 4);
    }
}
