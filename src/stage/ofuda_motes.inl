{
    int i;
    Vec4 delta;
    for (i = 0; i < 32; ++i) {
        switch (smoke->phase[i]) {
        case 0:
            copyVector(&smoke->position[i], &SHEET[0]);
            subtractVector(&delta, &SHEET[1], &SHEET[0]);
            scaleXYZ(&delta, &delta, randomUnit());
            addVector(&smoke->position[i], &smoke->position[i], &delta);
            subtractVector(&delta, &SHEET[2], &SHEET[0]);
            scaleXYZ(&delta, &delta, randomUnit());
            addVector(&smoke->position[i], &smoke->position[i], &delta);
            delta.x = (randomUnit() + -0.5f) * 6;
            delta.y = (randomUnit() + -0.5f) * 6;
            delta.z = (randomUnit() + -0.5f) * 6;
            delta.w = 0;
            addVector(&smoke->position[i], &smoke->position[i], &delta);
            smoke->velocity[i].x = 0;
            smoke->velocity[i].y = 0.4f;
            smoke->velocity[i].z = 0;
            smoke->velocity[i].w = 0;
#ifdef CENTER_SHEET
            addVector(&smoke->velocity[i], &smoke->velocity[i], &effect->direction);
#endif
            smoke->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            smoke->spin[i] = (randomUnit() + -0.5f) * 0.1f;
            smoke->tile[i] = (short)randomBelow(4);
            smoke->size[i] = randomUnit() * 8 + 12;
            smoke->life[i] = (short)randomBelow(30);
            smoke->duration[i] = smoke->life[i];
            smoke->alpha[i] = 0;
            ++smoke->phase[i];
            break;
        case 1:
            addVector(&smoke->position[i], &smoke->position[i], &smoke->velocity[i]);
            smoke->angle[i] = wrapAngle(smoke->angle[i] + smoke->spin[i]);
            if (smoke->life[i])
                --smoke->life[i];
#ifdef CENTER_SHEET
            else if (effect->life >= 180)
#else
            else
#endif
                smoke->phase[i] = 0;
            if (smoke->life[i] >= smoke->duration[i] * 2 / 3)
                smoke->alpha[i] = (unsigned char)((smoke->duration[i] - smoke->life[i]) << 3);
            else
                smoke->alpha[i] = (unsigned char)(smoke->life[i] << 2);
        }
    }
}
#undef SHEET
