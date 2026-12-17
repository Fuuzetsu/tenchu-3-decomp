    int i;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 20; ++i) {
        switch (current->phase[i]) {
        case 0:
#ifdef LIGHT_FIRST_SPARK
            if (i == 0) {
                color.x = 4;
                color.y = 2.4f;
                color.z = 1.5f;
                color.w = 3;
                addDynamicLight(&current->origin, &color, 100, 1, 0);
            }
#endif
            current->velocity[i].x = (randomUnit() + -0.5f) * SPARK_SPEED;
            current->velocity[i].y = (randomUnit() + -0.5f) * SPARK_SPEED;
            current->velocity[i].z = (randomUnit() + -0.5f) * SPARK_SPEED;
            current->velocity[i].w = 0;
            copyVector(&current->point[i][0], &current->origin);
            copyVector(&current->point[i][1], &current->point[i][0]);
            copyVector(&current->point[i][2], &current->point[i][0]);
            addVector(&current->point[i][3], &current->point[i][0], &current->velocity[i]);
            current->alpha[i] = (unsigned char)(randomBelow(16) + 239);
            current->life[i] = randomBelow(SPARK_LIFE);
            ++current->phase[i];
            break;
        case 1:
            // VC7.1 drops this test but keeps its register choices for the trail update.
            if (current->velocity[i].y) {}
            copyVector(&current->point[i][0], &current->point[i][1]);
            copyVector(&current->point[i][1], &current->point[i][2]);
            copyVector(&current->point[i][2], &current->point[i][3]);
            addVector(&current->point[i][3], &current->point[i][3], &current->velocity[i]);
            if (current->life[i])
                --current->life[i];
            else if (current->timer > SPARK_LIFE)
                current->phase[i] = 0;
            if (current->alpha[i] >= 16)
                current->alpha[i] -= 16;
            else
                current->alpha[i] = 0;
        }
    }
#undef LIGHT_FIRST_SPARK
#undef SPARK_LIFE
#undef SPARK_SPEED
