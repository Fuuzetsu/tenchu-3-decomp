#include "paired_effect.h"

void startPairedEffect(JointScene *scene, int option)
{
    switch (scene->firstShot) {
    case 41:
        createKaguraWolfEffect(scene, option);
    }
}

#define PLACE_MIST() \
    copyVector(&mist->position[slot], &mist->scene->position); \
    mist->position[slot].x += randomBelow(70) * 10.0f + -350.0f; \
    mist->position[slot].y = mist->scene->position.y; \
    mist->position[slot].z += randomBelow(70) * 10.0f + -350.0f; \
    mist->tile[slot] = 2

void createKaguraWolfEffect(JointScene *scene, int option)
{
    KaguraWolfEffect *mist = (KaguraWolfEffect *)createTask(updateKaguraWolfEffect, 23000,
        sizeof(KaguraWolfEffect), "EffectEnemyJointStealthKaguraWolf1");
    int slot;
    if (mist) {
        mist->alternate = drawKaguraWolfEffect;
        mist->group = 3;
        mist->scene = scene;
        mist->frame = 0;
        for (slot = 0; slot < 56; ++slot) {
            PLACE_MIST();
            mist->life[slot] = (unsigned char)((slot + 1) * (90.0f / 56));
        }
        mist->glowTime = 0;
        mist->angle = 0;
        mist->secondAngle = 0;
        mist->color = 0x804060;
        mist->fading = 0;
    }
}

void updateKaguraWolfEffect(void *data)
{
    KaguraWolfEffect *mist = (KaguraWolfEffect *)data;
    int slot;
    ++mist->frame;
    for (slot = 0; slot < 56; ++slot) {
        if (!mist->life[slot]) {
            PLACE_MIST();
            mist->life[slot] = 90;
        } else {
            mist->position[slot].z -= 4;
            --mist->life[slot];
        }
    }
    if (mist->frame > 180) {
        if (!mist->glowTime) {
            jointPosition(&mist->glow, &mist->scene->actors[2]->lighting, 8);
            mist->glow.y -= 300;
        }
        ++mist->glowTime;
        mist->angle = wrapAngle(mist->angle + 0.0052359877f);
        mist->secondAngle = wrapAngle(mist->secondAngle + 0.0034906585f);
        if (!mist->fading) {
            if (mist->alpha < 94)
                mist->alpha += 2;
            else
                mist->fading = 1;
        } else {
            if (mist->alpha > 34)
                mist->alpha -= 2;
            else
                mist->fading = 0;
        }
    }
    drawKaguraWolfEffect(data);
}
