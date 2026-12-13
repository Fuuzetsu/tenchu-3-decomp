#ifdef EXTERNAL_TIMER
#define AURA_TIME (*aura->timer)
PowerAura *CREATE_AURA(ModelLighting *model, short *timer)
#else
#define AURA_TIME aura->life
PowerAura *CREATE_AURA(ModelLighting *model, int duration)
#endif
{
    PowerAura *aura = (PowerAura *)createTask(UPDATE_AURA, 23000, sizeof(PowerAura), AURA_NAME);
    int joint, j;
    if (aura) {
        aura->alternate = DRAW_AURA;
        aura->group = 17;
        aura->model = model;
#ifdef EXTERNAL_TIMER
        aura->timer = timer;
#else
        aura->life = (short)(duration + 70);
#endif
        for (joint = 0; joint < 6; ++joint) {
            jointPosition(&aura->joint[joint], aura->model, powerJoints[joint]);
            for (j = 0; j < 4; ++j)
                aura->phase[joint][j] = 0;
            aura->intensity = 0;
        }
    }
    return aura;
}

void UPDATE_AURA(void *task)
{
    PowerAura *aura = (PowerAura *)task;
    int joint, j;
    Vec4 delta;
    if ((stageSignals & EndStage) ||
#ifndef EXTERNAL_TIMER
        !aura->life ||
#endif
        (aura->model->renderFlags & 0x400)) {
        destroyTask((Task *)task);
        return;
    }
#ifdef EXTERNAL_TIMER
    if (*aura->timer <= 0)
        return;
#endif
    for (joint = 0; joint < 6; ++joint) {
        jointPosition(&aura->joint[joint], aura->model, powerJoints[joint]);
        aura->joint[joint].y -= 5;
        for (j = 0; j < 4; ++j) {
            switch (aura->phase[joint][j]) {
            case 0:
                delta.x = (randomUnit() + -0.5f) * 20;
                delta.y = 0;
                delta.z = (randomUnit() + -0.5f) * 20;
                delta.w = 0;
                addVector(&aura->position[joint][j], &aura->joint[joint], &delta);
                aura->velocity[joint][j].x = 0;
                aura->velocity[joint][j].y = -randomUnit() * 0.5f - 0.4f;
                aura->velocity[joint][j].z = 0;
                aura->velocity[joint][j].w = 0;
                aura->tile[joint][j] = (short)randomBelow(4);
                aura->size[joint][j] = randomUnit() * 8 + 5;
                aura->alpha[joint][j] = 0;
                aura->remaining[joint][j] = (short)randomBelow(20);
                ++aura->phase[joint][j];
                break;
            case 1:
                aura->velocity[joint][j].y -= 0.05f;
                aura->velocity[joint][j].x += (randomUnit() + -0.5f) * 0.4f;
                aura->velocity[joint][j].z += (randomUnit() + -0.5f) * 0.4f;
                addVector(&aura->position[joint][j], &aura->position[joint][j], &aura->velocity[joint][j]);
                subtractVector(&delta, &aura->joint[joint], &aura->previous[joint]);
                addVector(&aura->position[joint][j], &aura->position[joint][j], &delta);
                if (!(aura->remaining[joint][j] % 5))
                    aura->tile[joint][j] = (short)((aura->tile[joint][j] + 1) & 3);
                aura->alpha[joint][j] += 2;
                if (aura->alpha[joint][j] > aura->remaining[joint][j] * 2)
                    aura->alpha[joint][j] = (unsigned char)(aura->remaining[joint][j] * 2);
                if (aura->remaining[joint][j])
                    --aura->remaining[joint][j];
                else if (AURA_TIME > 20)
                    aura->phase[joint][j] = 0;
            }
        }
        copyVector(&aura->previous[joint], &aura->joint[joint]);
#ifdef EXTERNAL_TIMER
        aura->intensity = (unsigned char)(AURA_TIME >> 2);
        if (aura->intensity > 5)
            aura->intensity = 5;
#else
        aura->intensity = (unsigned char)(AURA_TIME >> 1);
        if (aura->intensity > 10)
            aura->intensity = 10;
#endif
    }
#ifndef EXTERNAL_TIMER
#ifndef GOLD_AURA
    if (aura->life)
        --aura->life;
#endif
    if (aura->delay)
        --aura->delay;
#endif
    DRAW_AURA(task);
}

void DRAW_AURA(void *task)
{
    PowerAura *emitter = (PowerAura *)task;
    int numScreens = 1, screen;
#ifdef EXTERNAL_TIMER
    if (*emitter->timer <= 0)
        return;
    if ((missionFlags & 1) || gameplaySuspended())
#else
    if (emitter->delay || (missionFlags & 1) || gameplaySuspended())
#endif
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        RENDER_AURA(emitter, screen);
}

#undef AURA_TIME
#undef CREATE_AURA
#undef UPDATE_AURA
#undef DRAW_AURA
#undef RENDER_AURA
#undef AURA_NAME
