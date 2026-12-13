void UPDATE_FIRE(void *task)
{
    BurstFire *emitter = (BurstFire *)task;
    int i;
    if ((stageSignals & EndStage) || !emitter->life) {
        destroyTask((Task *)task);
        return;
    }
    for (i = 0; i < 20; ++i) {
        if (emitter->life > START_FIRE)
            break;
        switch (emitter->phase[i]) {
        case 0:
            emitter->group = 17;
            copyVector(&emitter->position[i], &emitter->center);
            emitter->velocity[i].x = randomUnit() + -0.5f;
            emitter->velocity[i].y = randomUnit() + -0.7f;
            emitter->velocity[i].z = randomUnit() + -0.5f;
            emitter->velocity[i].w = 0;
            scaleXYZ(&emitter->velocity[i], &emitter->velocity[i], 5);
#ifdef PLUME
            addVector(&emitter->position[i], &emitter->position[i], &emitter->velocity[i]);
#endif
            emitter->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            emitter->spin[i] = (randomUnit() + -0.5f) * FIRE_STEP;
#ifdef PLUME
            emitter->remaining[i] = (short)randomBelow(60);
            emitter->size[i] = randomUnit() * 5 + 20 + emitter->life;
            emitter->tile[i] = 0;
            emitter->alpha[i] = (unsigned char)emitter->remaining[i];
#else
            emitter->remaining[i] = (short)randomBelow(20);
            emitter->size[i] = randomUnit() * 5 + 60;
            emitter->tile[i] = (short)randomBelow(4);
            emitter->alpha[i] = (unsigned char)(60 - (20 - emitter->remaining[i]));
#endif
            ++emitter->phase[i];
            break;
        case 1:
            emitter->velocity[i].y -= FIRE_STEP;
            addVector(&emitter->position[i], &emitter->position[i], &emitter->velocity[i]);
            emitter->angle[i] = wrapAngle(emitter->angle[i] + emitter->spin[i]);
            if (emitter->remaining[i])
                --emitter->remaining[i];
            emitter->size[i] += 4;
            if (!(emitter->remaining[i] % TILE_PERIOD))
                ++emitter->tile[i];
            if (emitter->tile[i] > 3)
                emitter->tile[i] = 0;
            if (emitter->alpha[i] >= 1)
                emitter->alpha[i] -= 1;
#ifndef PLUME
            if (emitter->life < 25 && emitter->alpha[i] >= 1)
                emitter->alpha[i] -= 1;
#endif
            if (!emitter->remaining[i] && emitter->life > STOP_FIRE)
                emitter->phase[i] = 0;
        }
    }
    if (emitter->life)
        --emitter->life;
    DRAW_FIRE(task);
}

void DRAW_FIRE(void *task)
{
    BurstFire *emitter = (BurstFire *)task;
    int numScreens = 1, screen;
    if (emitter->life > START_FIRE)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        RENDER_FIRE(emitter, screen);
}

#undef UPDATE_FIRE
#undef DRAW_FIRE
#undef RENDER_FIRE
#undef START_FIRE
#undef STOP_FIRE
#undef TILE_PERIOD
#undef FIRE_STEP
