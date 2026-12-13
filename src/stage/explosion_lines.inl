void UPDATE_LINES(void *task)
{
    ExplosionLine *emitter = (ExplosionLine *)task;
    ExplosionLine *spark;
    int i, j;
    Matrix4 matrix;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        for (i = 0; i < 20; ++i) {
            spark = &emitter[i];
            spark->life = randomBelow(10) + START_LIFE;
            emitter[0].life = START_LIFE;
            emitter[19].life = START_LIFE + 10;
            spark->alpha = 96;
            spark->rotation.x = (-0.5f + randomUnit()) * 6.2831855f;
            spark->rotation.y = (-0.5f + randomUnit()) * 6.2831855f;
            spark->rotation.z = (-0.5f + randomUnit()) * 6.2831855f;
            spark->rotation.w = 1;
            for (j = 0; j < 4; ++j) {
                translateMatrix(&matrix, &identity, &explosionCorners[j]);
                rotateXYZ(&matrix, &matrix, &spark->rotation);
                translateMatrix(&matrix, &matrix, &emitter->origin);
                applyMatrix(&spark->corners[j], &matrix, &explosionCorners[j]);
                translateMatrix(&matrix, &identity, &explosionVelocity[j]);
                rotateXYZ(&matrix, &matrix, &spark->rotation);
                applyMatrix(&spark->velocity[j], &matrix, &explosionVelocity[j]);
            }
        }
        ++emitter->phase;
        break;
    case 1:
        for (i = 0; i < 20; ++i) {
            spark = &emitter[i];
            if (spark->life < 40) {
                if (spark->life < 27) {
                    for (j = 0; j < 4; ++j)
                        scaleXYZ(&spark->velocity[j], &spark->velocity[j], 0.8f);
                }
                for (j = 0; j < 4; ++j) {
                    spark->velocity[j].w = 0;
                    addVector(&spark->corners[j], &spark->corners[j], &spark->velocity[j]);
                }
                if (spark->alpha > 12)
                    spark->alpha -= 4;
                else if (spark->alpha > 1)
                    spark->alpha -= 1;
                else
                    spark->alpha = 0;
            }
        }
        DRAW_LINES(task);
    }
    for (i = 0; i < 20; ++i) {
        spark = &emitter[i];
        if (spark->life > 0)
            --spark->life;
    }
    if (!emitter[19].life)
        destroyTask(emitter);
}

void DRAW_LINES(void *task)
{
    ExplosionLine *emitter = (ExplosionLine *)task;
    int i, numScreens = 1, screen;
    ExplosionLine *particle;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
#if !LATE_LINES
        // The later batch keeps the view selected by the preceding effect.
        effectViewIndex = screen;
#endif
        for (i = 0; i < 20; ++i) {
            particle = &emitter[i];
            if (particle->life < 40)
                renderExplosionLine(particle, i, LATE_LINES);
        }
    }
}
#undef START_LIFE
#undef LATE_LINES
#undef UPDATE_LINES
#undef DRAW_LINES
