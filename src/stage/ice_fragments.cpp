#include "cut_quad.h"
#include "effect_surface.h"
#include "ice_effect.h"
#include "screen.h"

extern int effectViewIndex;

IceFragments *createIceFragments(const Vec4 *center)
{
    IceFragments *current = (IceFragments *)createTask(updateIceFragments, 23000, sizeof(IceFragments), "TICru");
    if (current) {
        current->alternate = drawIceFragments;
        current->group = 17;
        copyVector(&current->center, center);
        current->phase = 0;
        current->life = 60;
    }
    return current;
}

void updateIceFragments(void *data)
{
    IceFragments *current = (IceFragments *)data;
    int i, j;
    Vec4 delta;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        for (i = 0; i < 20; ++i) {
            delta.x = (randomUnit() + -0.5f) * 20;
            delta.y = (randomUnit() + -0.5f) * 20;
            delta.z = (randomUnit() + -0.5f) * 20;
            delta.w = 0;
            addVector(&current->position[i], &current->center, &delta);
            current->rotation[i].x = (randomUnit() + -0.5f) * 6.2831855f;
            current->rotation[i].y = (randomUnit() + -0.5f) * 6.2831855f;
            current->rotation[i].z = (randomUnit() + -0.5f) * 6.2831855f;
            current->rotation[i].w = 0;
            current->spin[i].x = (randomUnit() + -0.5f) * 0.2f;
            current->spin[i].y = (randomUnit() + -0.5f) * 0.2f;
            current->spin[i].z = (randomUnit() + -0.5f) * 0.2f;
            current->spin[i].w = 0;
            for (j = 0; j < 3; ++j) {
                current->local[i][j].x = (randomUnit() + -0.5f) * 24;
                current->local[i][j].z = (randomUnit() + -0.5f) * 24;
                current->local[i][j].y = current->local[i][j].w = 0;
                orientEffectPoint(&current->corners[i][j], &current->position[i],
                                  &current->local[i][j], &current->rotation[i]);
            }
            scaleXYZ(&current->velocity[i], &delta, 0.2f);
            current->timer[i] = (short)randomBelow(60);
        }
        ++current->phase;
        break;
    case 1:
        for (i = 0; i < 20; ++i) {
            current->velocity[i].y += 0.1f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            current->rotation[i].x = wrapAngle(current->rotation[i].x + current->spin[i].x);
            current->rotation[i].y = wrapAngle(current->rotation[i].y + current->spin[i].y);
            current->rotation[i].z = wrapAngle(current->rotation[i].z + current->spin[i].z);
            for (j = 0; j < 3; ++j)
                orientEffectPoint(&current->corners[i][j], &current->position[i],
                                  &current->local[i][j], &current->rotation[i]);
            current->alpha[i] = (unsigned char)(current->timer[i] * 2);
            if (current->timer[i])
                --current->timer[i];
        }
    }
    if (current->life)
        --current->life;
    drawIceFragments(data);
}

void drawIceFragments(void *data)
{
    IceFragments *current = (IceFragments *)data;
    int count = 1, i;
    if (!current->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderIceFragments(current);
    }
}

void renderIceFragments(IceFragments *fragments)
{
    ApiMatrix world, camera;
    ApiVector4 test;
    effectView(effectViewIndex, &camera);
    apiIdentity(&world);
    for (int i = 0; i < 20; ++i) {
        if (!fragments->timer[i])
            continue;
        int j;
        ScreenPoint face[3];
        for (j = 0; j < 3; ++j) {
            face[j].x = fragments->corners[i][j].x;
            face[j].y = -fragments->corners[i][j].y;
            face[j].z = fragments->corners[i][j].z;
        }
        face[0].color = (unsigned(fragments->alpha[i] / 2) << 24) | 0x808080;
        face[1].color = face[2].color = (unsigned(fragments->alpha[i]) << 24) | 0x808080;
        test.x = (face[0].x + face[1].x + face[2].x) / 3;
        test.y = (face[0].y + face[1].y + face[2].y) / 3;
        test.z = (face[0].z + face[1].z + face[2].z) / 3;
        test.w = 1;
        apiTransform4(&test, &test, &world);
        apiTransform4(&test, &test, &camera);
        if (rejectEffect(effectViewIndex, test))
            continue;
        beginEffect(effectViewIndex);
        appendEffectWord(EFFECT_ADDRESS((drawSolidFace<TriangleList, BlendOne>)));
        appendEffectFloat(test.z);
        appendEffectWord(WorldColorFormat);
        appendEffectWord(sizeof(ScreenPoint));
        appendEffectMatrix(&world);
        APPEND_SOLID_VERTEX(face[0]);
        APPEND_SOLID_VERTEX(face[1]);
        APPEND_SOLID_VERTEX(face[2]);
        endEffect();
    }
}
