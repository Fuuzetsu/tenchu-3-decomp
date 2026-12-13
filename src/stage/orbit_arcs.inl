    float advance, heading;
    int index, j;
    Vec4 offset, normal;
    for (index = 0; index < 3; ++index) {
        switch (bolt->phase[index]) {
        case 0:
            if (bolt->delay[index]) {
                --bolt->delay[index];
            } else {
                SPARK_JITTER(normal, 6.2831855f);
                heading = (randomUnit() + -0.5f) * 6.2831855f;
                advance = randomUnit() * 0.2f + 0.2f;
                for (j = 0; j < 8; ++j) {
                    copyVector(&bolt->point[index][j], &effect->center);
                    bolt->point[index][j].x += sine(heading) * radius;
                    bolt->point[index][j].z += cosine(heading) * radius;
                    alignEffectCorner(&bolt->point[index][j], &effect->center,
                                      &bolt->point[index][j], &normal);
                    heading = wrapAngle(heading + advance);
                }
                bolt->life[index] = (short)(randomBelow(5) + 2);
                ++bolt->phase[index];
            }
            break;
        case 1:
            for (j = 0; j < 8; ++j) {
                SPARK_JITTER(offset, 5);
                addVector(&bolt->point[index][j], &bolt->point[index][j], &offset);
                subtractVector(&offset, &effect->center, &effect->previous);
                addVector(&bolt->point[index][j], &bolt->point[index][j], &offset);
            }
            if (bolt->life[index])
                --bolt->life[index];
            else {
                bolt->phase[index] = 0;
                bolt->delay[index] = (short)randomBelow(60);
            }
        }
    }
