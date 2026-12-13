#include "bo_blood.h"
#include "effect_surface.h"

BoBlood *createBoBlood(ModelLighting *model)
{
    BoBlood *current = (BoBlood *)createTask(updateBoBlood, 23000, sizeof(BoBlood), "BObld");
    int i;
    if (current) {
        current->alternate = drawBoBlood;
        current->group = 17;
        current->model = model;
        current->life = 130;
        for (i = 0; i < 30; ++i)
            current->spray.phase[i] = 0;
        current->spray.landed = 0;
        for (i = 0; i < 5; ++i)
            current->streams.phase[i] = 0;
    }
    return current;
}

void updateBoBlood(void *data)
{
    BoBlood *current = (BoBlood *)data;
    Vec4 base;
    if ((stageSignals & EndStage) || !current->life || (current->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    jointPosition(&current->origin, current->model, 10);
    jointPosition(&base, current->model, 20);
    subtractVector(&current->direction, &current->origin, &base);
    scaleXYZ(&current->direction, &current->direction, 0.1f);
    if (current->life)
        --current->life;
    updateBoSpray(current, &current->spray);
    updateBoStreams(current, &current->streams);
}

void drawBoBlood(void *data)
{
    BoBlood *current = (BoBlood *)data;
    drawBoSpray(current, &current->spray);
    drawBoStreams(current, &current->streams);
}

void updateBoSpray(BoBlood *effect, BoSpray *spray)
{
    int i;
    for (i = 0; i < 30; ++i) {
        switch (spray->phase[i]) {
        case 0:
            spray->timer[i] = (short)randomBelow(20);
            ++spray->phase[i];
            break;
        case 1:
            if (spray->timer[i])
                --spray->timer[i];
            else
                ++spray->phase[i];
            break;
        case 2:
            copyVector(&spray->position[i], &effect->origin);
            spray->velocity[i].x = (randomUnit() + -0.5f) * 3;
            spray->velocity[i].y = (randomUnit() + -0.5f) * 3;
            spray->velocity[i].z = (randomUnit() + -0.5f) * 3;
            spray->velocity[i].w = 0;
            addVector(&spray->velocity[i], &effect->direction, &spray->velocity[i]);
            spray->timer[i] = 110;
            spray->tile[i] = (short)randomBelow(4);
            spray->size[i] = randomUnit() * 20 + 10;
            spray->alpha[i] = 110;
            ++spray->phase[i];
            break;
        case 3:
            if (i == 0)
                checkBoContact(spray, i);
            spray->velocity[i].y += 0.5f;
            addVector(&spray->position[i], &spray->position[i], &spray->velocity[i]);
            if (spray->timer[i])
                --spray->timer[i];
            if (spray->timer[i] % 10 == 0) {
                ++spray->tile[i];
                if (spray->tile[i] > 3)
                    spray->tile[i] = 0;
            }
            spray->size[i] += 0.8f;
            if (spray->alpha[i] >= 1)
                spray->alpha[i] -= 1;
        }
    }
    drawBoSpray(effect, spray);
}

void checkBoContact(BoSpray *spray, int drop)
{
    CollisionBody body;
    CollisionResult hit;
    int result;
    Vec4 normal;
    float height;

    if (spray->timer[drop] > 0 && !spray->landed) {
        copyVector(&body.position, &spray->position[drop]);
        body.radius = 40;
        result = traceBody(&body, &spray->velocity[drop], &hit, 0x40000, 0x200050);
        if (result) {
            normal.x = FLOAT_COMPONENT(hit.face.normal.x);
            normal.y = FLOAT_COMPONENT(hit.face.normal.y);
            normal.z = FLOAT_COMPONENT(hit.face.normal.z);
            normal.w = 1;
            height = effectClearance(&spray->position[0], body.radius);
            createBoMarks(&hit.point, &normal, height);
            createBoSteam(&hit.point);
        } else {
            result = traceEffectGround(&height, spray->position[drop].x, spray->position[drop].y + 50,
                                        spray->position[drop].z, &normal);
            if (spray->position[drop].y > height)
                result = 0;
            if (result && !spray->landed) {
                spray->position[drop].x = FLOAT_COMPONENT(spray->position[drop].x);
                spray->position[drop].y = height - 3;
                spray->position[drop].z = FLOAT_COMPONENT(spray->position[drop].z);
                spray->position[drop].w = FLOAT_COMPONENT(spray->position[drop].w);
                createBoMarks(&spray->position[drop], &normal, height);
                createBoSteam(&spray->position[drop]);
                spray->landed = 1;
            }
        }
    }
}

void drawBoSpray(BoBlood *effect, BoSpray *spray)
{
    renderBoSpray(effect, spray);
}

void updateBoStreams(BoBlood *effect, BoStreams *spray)
{
    int i, j;
    for (i = 0; i < 5; ++i) {
        switch (spray->phase[i]) {
        case 0:
            spray->timer[i] = (short)randomBelow(10);
            ++spray->phase[i];
            break;
        case 1:
            if (spray->timer[i])
                --spray->timer[i];
            else
                ++spray->phase[i];
            break;
        case 2:
            for (j = 0; j < 20; ++j)
                copyVector(&spray->position[i][j], &effect->origin);
            spray->velocity[i].x = (randomUnit() + -0.5f) * 3;
            spray->velocity[i].y = (randomUnit() + -0.5f) * 3;
            spray->velocity[i].z = (randomUnit() + -0.5f) * 3;
            spray->velocity[i].w = 0;
            addVector(&spray->velocity[i], &effect->direction, &spray->velocity[i]);
            spray->length[i] = (short)(randomBelow(10) + 10);
            spray->timer[i] = 120;
            spray->tile[i] = (short)randomBelow(2);
            spray->size[i] = randomUnit() * 20 + 10;
            spray->alpha[i] = 120;
            ++spray->phase[i];
            break;
        case 3:
            spray->velocity[i].y += 0.5f;
            for (j = 19; j > 0; --j)
                copyVector(&spray->position[i][j], &spray->position[i][j - 1]);
            addVector(&spray->position[i][0], &spray->position[i][0], &spray->velocity[i]);
            if (spray->timer[i])
                --spray->timer[i];
            spray->size[i] += 0.5f;
            if (spray->alpha[i] >= 3)
                spray->alpha[i] -= 3;
        }
    }
    drawBoStreams(effect, spray);
}

void drawBoStreams(BoBlood *effect, BoStreams *spray)
{
    renderBoStreams(effect, spray);
}
