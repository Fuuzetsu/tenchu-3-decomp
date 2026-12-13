// A lifetime above 25 delays drawing. Slot zero ends the whole task.
{
    WaterSpray *spray = (WaterSpray *)task;
    int i;
    if ((stageSignals & EndStage) || !spray->life[0]) {
        destroyTask((Task *)task);
        return;
    }
    switch (spray->phase) {
    case 0:
        for (i = 0; i < 4; ++i) {
            copyVector(&spray->position[i], &spray->center);
#ifdef FINE
            spray->position[i].x += (randomUnit() + -0.5f) * 5;
            spray->position[i].z += (randomUnit() + -0.5f) * 5;
            subtractVector(&spray->velocity[i], &spray->position[i], &spray->center);
            spray->velocity[i].y = -3;
#else
            spray->position[i].x += (randomUnit() + -0.5f) * 40;
            spray->position[i].z += (randomUnit() + -0.5f) * 40;
#ifndef STANDING
            if (!spray->spread) {
                subtractVector(&spray->velocity[i], &spray->position[i], &spray->center);
                normalizedVector(&spray->velocity[i], &spray->velocity[i]);
                scaleXYZ(&spray->velocity[i], &spray->velocity[i], 2);
                spray->velocity[i].y = -5;
            } else {
                subtractVector(&spray->velocity[i], &spray->position[i], &spray->center);
                scaleXYZ(&spray->velocity[i], &spray->velocity[i], 0.4f);
                spray->velocity[i].y = -4.5f;
            }
#endif
#endif
            spray->tile[i] = 0;
#ifdef FINE
            spray->size[i] = 36;
#else
            spray->size[i] = 40;
#endif
#ifdef STANDING
            spray->alpha[i] = 120;
#else
            spray->alpha[i] = 45;
#endif
        }
#ifndef STANDING
        spray->life[0] = 25;
        for (i = 1; i < 4; ++i)
            spray->life[i] = (short)(randomBelow(10) + 25);
#endif
        ++spray->phase;
        break;
    case 1:
        for (i = 0; i < 4; ++i) {
#ifdef FINE
            spray->velocity[i].y += 0.17f;
            addVector(&spray->position[i], &spray->position[i], &spray->velocity[i]);
#elif !defined(STANDING)
            spray->velocity[i].y += 0.2f;
            addVector(&spray->position[i], &spray->position[i], &spray->velocity[i]);
            scaleXYZ(&spray->velocity[i], &spray->velocity[i], 0.91f);
#endif
            if (spray->tile[i] < 3 && spray->life[i] % 10 == 0)
                spray->tile[i] = (short)(spray->tile[i] + 1);
#ifdef STANDING
            if (spray->life[i] <= 25 && spray->tile[i] && spray->size[i] >= 1.2f)
                spray->size[i] -= 1.2f;
            if (spray->life[i] <= 25 && spray->alpha[i] >= 3)
                spray->alpha[i] -= 3;
#else
            if (spray->life[i] <= 25)
#ifdef FINE
                spray->size[i] += 0.1f;
#else
                spray->size[i] += 2;
#endif
            if (spray->life[i] <= 25 && spray->alpha[i] >= 2)
                spray->alpha[i] -= 2;
#endif
            if (spray->life[i])
                --spray->life[i];
        }
#ifdef STANDING
        drawStandingSpray(task);
#else
        drawWaterSpray(task);
#endif
    }
}
#undef FINE
#undef STANDING
