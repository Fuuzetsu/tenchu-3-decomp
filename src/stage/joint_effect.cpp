#include "paired_effect.h"

extern int effectViewIndex;

void startJointEffect(JointScene *scene, int option)
{
    createPlayerJointEffect(scene, option);
}

void createPlayerJointEffect(JointScene *scene, int option)
{
    PlayerJointEffect *mist = (PlayerJointEffect *)createTask(updatePlayerJointEffect, 23000,
        sizeof(PlayerJointEffect), "EffectJointStealthPlayer");
    int slot;
    if (mist) {
        mist->alternate = drawPlayerJointEffect;
        mist->group = 3;
        mist->scene = scene;
        mist->frame = 0;
        for (slot = 0; slot < 100; ++slot) {
            mist->angle[slot] = 0;
            mist->spin[slot] = 0;
            mist->phase[slot] = 0;
        }
        mist->scroll = 0;
    }
}

void updatePlayerJointEffect(void *data)
{
    PlayerJointEffect *mist = (PlayerJointEffect *)data;
    int slot;
    ++mist->frame;
    for (slot = 0; slot < 100; ++slot) {
        switch (mist->phase[slot]) {
        case 0:
            mist->x[slot] = randomUnit() * 640;
            mist->y[slot] = randomUnit() * 448 + 50;
            mist->vx[slot] = (randomUnit() + -0.5f) * 0.5f;
            mist->vy[slot] = (randomUnit() + -1.0f) * 0.5f;
            mist->angle[slot] = (randomUnit() + -0.5f) * 6.2831855f;
            mist->spin[slot] = (randomUnit() + -0.5f) * 0.05f;
            mist->tile[slot] = (short)randomBelow(4);
            mist->size[slot] = randomUnit() * 100 + 150;
            mist->life[slot] = (short)randomBelow(60);
            mist->alpha[slot] = 0;
            ++mist->phase[slot];
            break;
        case 1:
            mist->vy[slot] -= 0.01f;
            mist->x[slot] += mist->vx[slot];
            mist->y[slot] += mist->vy[slot];
            if (mist->x[slot] < -50 || mist->x[slot] >= 690)
                mist->phase[slot] = 0;
            if (mist->y[slot] < -50 || mist->y[slot] >= 498)
                mist->phase[slot] = 0;
            mist->angle[slot] = wrapAngle(mist->angle[slot] + mist->spin[slot]);
            mist->size[slot] += 0.01f;
            if (mist->life[slot]) {
                --mist->life[slot];
                ++mist->alpha[slot];
            } else if (mist->alpha[slot]) {
                --mist->alpha[slot];
            } else {
                mist->phase[slot] = 0;
            }
        }
    }
    if (++mist->scroll > 640)
        mist->scroll = 640;
    drawPlayerJointEffect(data);
}

void drawPlayerJointEffect(void *data)
{
    PlayerJointEffect *mist = (PlayerJointEffect *)data;
    if ((stageSignals & EndStage) || !stageActors.jointSceneActive) {
        destroyTask(mist);
        return;
    }
    effectViewIndex = 0;
    renderJointOverlay(mist);
    effectViewIndex = 1;
    renderJointOverlay(mist);
}
