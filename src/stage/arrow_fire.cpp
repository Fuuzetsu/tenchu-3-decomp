#include "arrow_fire.h"
#include "screen.h"

ArrowFire *startArrowFire(ModelLighting *model, float seconds, short side)
{
    ArrowFire *mist = (ArrowFire *)createTask(updateArrowFire, 22999, sizeof(ArrowFire), "backB");
    if (mist) {
        mist->group = 17;
        mist->timer = (short)truncateFloat(seconds * (gameFlags & Timing50Hz ? 50.0f : 60.0f));
        mist->model = model;
        mist->side = side;
        mist->phase = 0;
    }
    return mist;
}

void updateArrowFire(void *data)
{
    ArrowFire *mist = (ArrowFire *)data;
    int slot;
    if ((stageSignals & EndStage) || !mist->timer || (mist->model->renderFlags & 0x400)) {
        mist->fire->stop = 1;
        mist->smoke->stop = 1;
        destroyTask((Task *)data);
        return;
    }
    switch (mist->phase) {
    case 0:
        ++mist->phase;
        break;
    case 1:
        jointPosition(&mist->position, mist->model, 9);
        mist->smoke = (ArrowFireCloud *)createTask(updateArrowSmoke, 23000, sizeof(ArrowFireCloud), "FAsmk");
        mist->smoke->alternate = drawArrowSmoke;
        mist->smoke->group = 17;
        for (slot = 0; slot < 10; ++slot)
            mist->smoke->phase[slot] = 0;
        mist->smoke->origin = &mist->position;
        mist->smoke->stop = 0;
        mist->fire = (ArrowFireCloud *)createTask(updateArrowFlames, 23000, sizeof(ArrowFireCloud), "FAfire");
        mist->fire->alternate = drawArrowFlames;
        mist->fire->group = 17;
        for (slot = 0; slot < 10; ++slot)
            mist->fire->phase[slot] = 0;
        mist->fire->origin = &mist->position;
        mist->fire->stop = 0;
        ++mist->phase;
        break;
    case 2:
        if (mist->side == 0) {
            jointPosition(&mist->position, mist->model, 9);
            mist->position.x += sine(mist->model->rotation.y) * 20;
            mist->position.z += cosine(mist->model->rotation.y) * 20;
        } else if (mist->side == 1) {
            jointPosition(&mist->position, mist->model, 8);
            mist->position.x -= sine(mist->model->rotation.y) * 20;
            mist->position.z -= cosine(mist->model->rotation.y) * 20;
        }
        break;
    }
    if (mist->timer)
        --mist->timer;
}
