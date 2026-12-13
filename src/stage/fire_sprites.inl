void UPDATE_SPRITES(void *task)
{
    FIRE_TASK *emitter = (FIRE_TASK *)task;
    int slot;
#ifndef SMOKE_SPRITES
    Vec4 light;
#endif
    if ((stageSignals & EndStage) || emitter->stop) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        emitter->group = 17;
        for (slot = 0; slot < 6; ++slot)
            RESET_SPRITE(emitter, slot);
        ++emitter->phase;
        break;
    case 1:
        if (positionIsActive(emitter->position)) {
#ifndef SMOKE_SPRITES
            // Stored locally, with no light submission in this build.
            light.x = 4;
            light.y = 2;
            light.z = 1;
            light.w = 2;
#endif
            for (slot = 0; slot < 6; ++slot) {
#ifdef SMOKE_SPRITES
                if (emitter->alpha[slot] < 5)
                    RESET_SPRITE(emitter, slot);
                emitter->velocity[slot].y -= 0.05f;
#else
                if (emitter->alpha[slot] < 32)
                    RESET_SPRITE(emitter, slot);
                emitter->velocity[slot].y += 0.05f;
#endif
                emitter->velocity[slot].x += (randomUnit() + -0.5f) * 0.5f;
                emitter->velocity[slot].z += (randomUnit() + -0.5f) * 0.5f;
                addVector(&emitter->points[slot], &emitter->points[slot], &emitter->velocity[slot]);
#ifdef SMOKE_SPRITES
                emitter->size[slot] += 1;
                if (emitter->alpha[slot] >= 5)
                    emitter->alpha[slot] -= 5;
                if (emitter->tile[slot] < 3 && !(emitter->alpha[slot] % 40))
                    ++emitter->tile[slot];
#else
                emitter->size[slot] -= 0.5f;
                if (emitter->alpha[slot] > 19)
                    emitter->alpha[slot] -= 19;
#endif
            }
        }
        DRAW_SPRITES(task);
    }
}

void RESET_SPRITE(FIRE_TASK *fire, int i)
{
    if (!i) {
        copyVector(&fire->points[0], fire->position);
        fire->points[0].y -= 5;
    } else {
        copyVector(&fire->points[i], fire->position);
        fire->points[i].x += (randomUnit() + -0.5f) * 10;
        fire->points[i].z += (randomUnit() + -0.5f) * 10;
    }
    fire->velocity[i].x = 0;
#ifdef SMOKE_SPRITES
    fire->velocity[i].y = randomUnit() + -2;
#else
    fire->velocity[i].y = randomUnit() + -3;
#endif
    fire->velocity[i].z = 0;
    fire->velocity[i].w = 0;
    fire->size[i] = randomUnit() * 3 + 7;
#ifdef SMOKE_SPRITES
    fire->alpha[i] = (unsigned char)randomBelow(140);
    fire->tile[i] = 0;
#else
    fire->alpha[i] = (unsigned char)(randomBelow(16) + 220);
#endif
}

void DRAW_SPRITES(void *task)
{
    FIRE_TASK *emitter = (FIRE_TASK *)task;
    int numScreens = 1, screen;
    if (!emitter->phase)
        return;
    if (positionIsActive(emitter->position)) {
        if (gameFlags & SplitScreen)
            numScreens = 2;
        for (screen = 0; screen < numScreens; ++screen)
            RENDER_SPRITES(emitter, screen);
    }
}

#undef FIRE_TASK
#undef UPDATE_SPRITES
#undef DRAW_SPRITES
#undef RENDER_SPRITES
#undef RESET_SPRITE
