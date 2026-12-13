// The snow versions share the four-slot layout of the water spray.
// They animate all four tiles in a loop and draw for 45 ticks.
{
    WaterSpray *spray = (WaterSpray *)task;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    switch (spray->phase) {
    case 0:
        for (i = 0; i < 4; ++i) {
            copyVector(&spray->position[i], &spray->center);
#ifdef FINE_SNOW
            spray->position[i].x += (randomUnit() + -0.5f) * 5;
            spray->position[i].z += (randomUnit() + -0.5f) * 5;
            subtractVector(&spray->velocity[i], &spray->position[i], &spray->center);
            scaleXYZ(&spray->velocity[i], &spray->velocity[i], 0.5f);
            spray->velocity[i].y = -3;
            spray->tile[i] = (short)randomBelow(4);
            spray->size[i] = randomUnit() * 4 + 12;
#else
            spray->position[i].x += (randomUnit() + -0.5f) * 40;
            spray->position[i].z += (randomUnit() + -0.5f) * 40;
            if (!spray->spread) {
                subtractVector(&spray->velocity[i], &spray->position[i], &spray->center);
                normalizedVector(&spray->velocity[i], &spray->velocity[i]);
                scaleXYZ(&spray->velocity[i], &spray->velocity[i], 2);
                spray->velocity[i].y = -5;
            } else {
                subtractVector(&spray->velocity[i], &spray->position[i], &spray->center);
                scaleXYZ(&spray->velocity[i], &spray->velocity[i], 0.2f);
                spray->velocity[i].y = -4.5f;
            }
            spray->tile[i] = (short)randomBelow(4);
            spray->size[i] = randomUnit() * 4 + 16;
#endif
            spray->alpha[i] = 165;
        }
        spray->life[0] = 45;
        for (i = 1; i < 4; ++i)
            spray->life[i] = (short)(randomBelow(10) + 45);
        ++spray->phase;
        break;
    case 1:
        for (i = 0; i < 4; ++i) {
            spray->velocity[i].y += 0.2f;
            addVector(&spray->position[i], &spray->position[i], &spray->velocity[i]);
#ifndef FINE_SNOW
            scaleXYZ(&spray->velocity[i], &spray->velocity[i], 0.91f);
#endif
            if (spray->life[i] % 10 == 0)
                spray->tile[i] = (short)(spray->tile[i] + 1);
            if (spray->tile[i] >= 4)
                spray->tile[i] = (short)(spray->tile[i] - 4);
            if (spray->life[i] <= 45)
#ifdef FINE_SNOW
                spray->size[i] += 0.3f;
#else
                spray->size[i] += 0.5f;
#endif
            if (spray->life[i] <= 45 && spray->alpha[i] >= 4)
                spray->alpha[i] -= 4;
#ifdef FINE_SNOW
            if (spray->life[i])
                --spray->life[i];
#else
            --spray->life[i];
#endif
        }
        drawSnowSpray(spray);
    }
    if (spray->life[0] <= 0)
        destroyTask((Task *)task);
}
#undef FINE_SNOW
