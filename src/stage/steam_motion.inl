    Steam *current = (Steam *)data;
    int i;
    Vec4 drift;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 40; ++i) {
        switch (current->phase[i]) {
        case 0:
            drift.x = (randomUnit() + -0.5f) * spread;
            drift.y = 0;
            drift.z = (randomUnit() + -0.5f) * spread;
            drift.w = 0;
            addVector(&current->position[i], &current->center, &drift);
            drift.x = randomUnit() + -0.5f;
            drift.y = randomUnit() + -0.5f;
            drift.z = randomUnit() + -0.5f;
            drift.w = 0;
            addVector(&current->velocity[i], &current->direction, &drift);
            current->tile[i] = (short)randomBelow(4);
            current->size[i] = randomUnit() * variance + base;
            current->alpha[i] = 0;
            current->timer[i] = (short)randomBelow(60);
            ++current->phase[i];
            break;
        case 1:
            scaleXYZ(&current->velocity[i], &current->velocity[i], 0.97f);
            if (stageWind)
                addVector(&current->position[i], &current->position[i], &stageWind->velocity);
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            current->size[i] += growth;
            current->alpha[i] = (unsigned char)current->timer[i];
            if (current->timer[i])
                --current->timer[i];
            else if (current->life > 60)
                current->phase[i] = 0;
        }
    }
    if (current->life)
        --current->life;
    drawSteam(data);
