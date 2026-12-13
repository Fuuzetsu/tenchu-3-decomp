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
#define JOINT_MIST_SLOTS 100
#include "joint_mist.inl"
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
