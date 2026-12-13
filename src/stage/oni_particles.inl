// Fire and heat distortion sample the same line between joints 14 and 15.
    if ((stageSignals & EndStage) || current->stop || (current->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    if (!oniEffectVisible(current->model, *current->health))
        return;
    jointPosition(&current->base, current->model, 14);
    jointPosition(&current->axis, current->model, 15);
    subtractVector(&current->axis, &current->axis, &current->base);
    for (i = 0; i < int(sizeof(current->phase) / sizeof(short)); ++i) {
        switch (current->phase[i]) {
        case 0:
            scaleXYZ(&current->position[i], &current->axis, randomUnit() + 0.3f);
            addVector(&current->position[i], &current->position[i], &current->base);
            delta.x = (randomUnit() + -0.5f) * 5;
            delta.y = (randomUnit() + -1.0f) * 2;
            delta.z = (randomUnit() + -0.5f) * 5;
            delta.w = 0;
            addVector(&current->position[i], &current->position[i], &delta);
#ifdef ONI_FLAME
            scaleXYZ(&current->velocity[i], &delta, 0.5f);
            current->angle[i] = (randomUnit() + -0.5f) * 3.1415927f;
            current->spin[i] = (randomUnit() + -0.5f) * 0.5f;
#else
            scaleXYZ(&current->velocity[i], &delta, 1);
#endif
            current->life[i] = (short)randomBelow(30);
            current->radius[i] = 20;
#ifdef ONI_FLAME
            current->alpha[i] = (unsigned char)(current->life[i] * 8);
            current->tile[i] = (short)randomBelow(4);
#endif
            ++current->phase[i];
            break;
        case 1:
            scaleXYZ(&current->velocity[i], &current->velocity[i], 0.95f);
            current->velocity[i].y -= 0.25f;
            if (stageWind)
                addVector(&current->position[i], &current->position[i], &stageWind->velocity);
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
#ifdef ONI_FLAME
            current->angle[i] = wrapAngle(current->angle[i] + current->spin[i]);
#endif
            if (current->life[i])
                --current->life[i];
            else
                current->phase[i] = 0;
            current->radius[i] -= 0.4f;
#ifdef ONI_FLAME
            if (current->alpha[i] >= 8)
                current->alpha[i] -= 8;
            if (current->life[i] % 6 == 0)
                ++current->tile[i];
            if (current->tile[i] > 3)
                current->tile[i] = 0;
#endif
        }
    }
