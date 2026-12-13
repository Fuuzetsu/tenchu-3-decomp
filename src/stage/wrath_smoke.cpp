#include "screen.h"
#include "wrath.h"

Task *createWrathSmoke(Vec4 *position)
{
    WrathSmoke *mist = (WrathSmoke *)createTask(updateWrathSmoke, 23000, sizeof(WrathSmoke), "WOHsm");
    int slot;
    if (mist) {
        mist->alternate = drawWrathSmoke;
        mist->group = 3;
        copyVector(&mist->center, position);
        mist->emission = 50;
        mist->life = (short)(mist->emission + 10);
        for (slot = 0; slot < 30; ++slot)
            mist->phase[slot] = 0;
    }
    return mist;
}

void updateWrathSmoke(void *task)
{
    WrathSmoke *mist = (WrathSmoke *)task;
    int slot;
    float heading;
    Vec4 delta;
    if ((stageSignals & EndStage) || !mist->life) {
        destroyTask((Task *)task);
        return;
    }
    for (slot = 0; slot < 30; ++slot) {
        switch (mist->phase[slot]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 30;
            delta.y = (randomUnit() + -0.5f) * 20;
            delta.z = (randomUnit() + -0.5f) * 30;
            delta.w = 0;
            addVector(&mist->position[slot], &mist->center, &delta);
            heading = wrapAngle(slot / 30.0f * 6.2831855f);
            mist->velocity[slot].x = sine(heading) * 15;
            mist->velocity[slot].y = 0;
            mist->velocity[slot].z = cosine(heading) * 15;
            mist->velocity[slot].w = 0;
            if (mist->emission < 40)
                scaleXYZ(&mist->velocity[slot], &mist->velocity[slot], 0.4f);
            mist->size[slot] = randomUnit() * 50 + 100;
            mist->tile[slot] = (short)randomBelow(4);
            mist->alpha[slot] = 0;
            mist->remaining[slot] = (short)randomBelow(40);
            ++mist->phase[slot];
            break;
        case 1:
            if (mist->emission > 10)
                scaleXYZ(&mist->velocity[slot], &mist->velocity[slot], 0.9f);
            else
                scaleXYZ(&mist->velocity[slot], &mist->velocity[slot], 0.98f);
            mist->velocity[slot].y -= 0.15f;
            addVector(&mist->position[slot], &mist->position[slot], &mist->velocity[slot]);
            mist->size[slot] -= 0.5f;
            mist->alpha[slot] = (unsigned char)mist->remaining[slot];
            if (mist->remaining[slot])
                --mist->remaining[slot];
            else if (mist->life > 40)
                mist->phase[slot] = 0;
            break;
        }
    }
    drawWrathSmoke(task);
    if (mist->emission)
        --mist->emission;
    if (mist->life)
        --mist->life;
}

void drawWrathSmoke(void *task)
{
    WrathSmoke *effect = (WrathSmoke *)task;
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderWrathSmoke(effect, screen);
}
