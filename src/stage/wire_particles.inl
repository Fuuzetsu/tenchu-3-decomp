// Both layers expand and fade. The larger layer follows the contact plane
// and waits for the initial burst to disperse before it starts.
#ifdef WALL_PLANE
void updateWireEffect(void *data)
#else
void updateWireBurst(void *data)
#endif
{
    WireCloud *mist = (WireCloud *)data;
    int slot;
    Vec4 delta;
    if ((stageSignals & EndStage) || !mist->timer || (mist->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
#ifdef WALL_PLANE
    if (mist->timer < 40) {
#endif
        for (slot = 0; slot < 20; ++slot) {
            switch (mist->phase[slot]) {
            case 0:
                copyVector(&mist->position[slot], &mist->origin);
#ifdef WALL_PLANE
                delta.x = (randomUnit() + -0.5f) * 200;
                delta.y = 0;
                delta.z = (randomUnit() + -0.5f) * 200;
                delta.w = 0;
                orientEffectPoint(&mist->position[slot], &mist->position[slot], &delta, &mist->axis);
#else
                delta.x = (randomUnit() + -0.5f) * 60;
                delta.y = (randomUnit() + -0.5f) * 60;
                delta.z = (randomUnit() + -0.5f) * 60;
                delta.w = 0;
                addVector(&mist->position[slot], &mist->position[slot], &delta);
#endif
                subtractVector(&mist->velocity[slot], &mist->position[slot], &mist->origin);
                normalizedVector(&mist->velocity[slot], &mist->velocity[slot]);
#ifdef WALL_PLANE
                scaleXYZ(&mist->velocity[slot], &mist->velocity[slot], randomUnit() * 2 + 2);
                mist->velocity[slot].w = 0;
                mist->life[slot] = randomBelow(30);
                mist->size[slot] = randomUnit() * 90 + 90;
#else
                scaleXYZ(&mist->velocity[slot], &mist->velocity[slot], randomUnit() * 3 + 2);
                mist->velocity[slot].w = 0;
                mist->life[slot] = randomBelow(40);
                mist->size[slot] = randomUnit() * 30 + 30;
#endif
                mist->alpha[slot] = (unsigned char)mist->life[slot];
                ++mist->phase[slot];
                break;
            case 1:
                scaleXYZ(&mist->velocity[slot], &mist->velocity[slot], 0.95f);
                addVector(&mist->position[slot], &mist->position[slot], &mist->velocity[slot]);
                mist->position[slot].w = 1;
                if (mist->life[slot])
                    --mist->life[slot];
#ifdef WALL_PLANE
                else if (mist->timer > 20)
#else
                else if (mist->timer > 40)
#endif
                    mist->phase[slot] = 0;
                mist->size[slot] += 0.5f;
                if (mist->alpha[slot] >= 1)
                    mist->alpha[slot] = mist->alpha[slot] - 1;
            }
        }
#ifdef WALL_PLANE
        drawWireCloud(data);
    }
#endif
    if (mist->timer)
        --mist->timer;
#ifndef WALL_PLANE
    drawWireCloud(data);
#endif
}
