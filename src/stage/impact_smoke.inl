    int i;
    Vec4 offset;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 5; ++i) {
        switch (current->phase[i]) {
        case 0:
            copyVector(&current->position[i], &current->origin);
            offset.x = (randomUnit() + -0.5f) * 6;
            offset.y = (randomUnit() + RISE_BIAS) * 4;
            offset.z = (randomUnit() + -0.5f) * 6;
            offset.w = 0;
            addVector(&current->position[i], &current->position[i], &offset);
            scaleXYZ(&current->velocity[i], &offset, 1);
            current->life[i] = randomBelow(PUFF_LIFE);
            current->tile[i] = randomBelow(4);
            current->alpha[i] = (unsigned char)(current->life[i] * 4 + MIN_ALPHA);
            current->radius[i] = PUFF_RADIUS;
            ++current->phase[i];
            break;
        case 1:
            scaleXYZ(&current->velocity[i], &current->velocity[i], 0.95f);
            current->velocity[i].y -= 0.02f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            if (current->life[i])
                --current->life[i];
            else if (current->timer > PUFF_LIFE)
                current->phase[i] = 0;
            if (!(current->life[i] % 5))
                ++current->tile[i];
            if (current->tile[i] > 3)
                current->tile[i] = 0;
            if (current->alpha[i] >= 4)
                current->alpha[i] -= 4;
            current->radius[i] += 1;
        }
    }
#undef RISE_BIAS
#undef PUFF_LIFE
#undef MIN_ALPHA
#undef PUFF_RADIUS
