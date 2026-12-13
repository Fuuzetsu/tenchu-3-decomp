{
    int i;
    float angle;
    Vec4 delta;
    Matrix4 matrix, transform;
#ifdef GERO_TRAILS
    GeroTrails *emitter = (GeroTrails *)data;
    int j;
#define HEAD(index) emitter->position[index][0]
#else
    GeroSpray *emitter = (GeroSpray *)data;
#define HEAD(index) emitter->position[index]
#endif
    if ((stageSignals & EndStage) || !emitter->life || (emitter->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < DROP_COUNT; ++i) {
        switch (emitter->phase[i]) {
        case 0:
            if (!i)
                emitter->group = 17;
            jointPosition(&HEAD(i), emitter->model, 11);
#ifdef GERO_TRAILS
            for (j = 1; j < 20; ++j)
                copyVector(&emitter->position[i][j], &HEAD(i));
#endif
            angle = (-0.5f + randomUnit()) * 0.7853982f;
            applyRotationY(&transform, &identity, angle);
            applyRotationX(&transform, &transform, -1.57079637f);
            applyMatrix(&delta, &transform, &emitter->direction);
            scaleXYZ(&delta, &delta, 2);
            attachmentMatrix(&matrix, emitter->model, 10, 0);
            applyMatrix(&emitter->velocity[i], &matrix, &delta);
#ifdef GERO_TRAILS
            emitter->velocity[i].y -= randomUnit() * 2;
#else
            emitter->velocity[i].y -= randomUnit();
#endif
            scaleXYZ(&delta, &emitter->velocity[i], 8);
            addVector(&HEAD(i), &HEAD(i), &delta);
#ifdef GERO_TRAILS
            scaleXYZ(&emitter->direction, &emitter->direction, 0.98f);
            emitter->timer[i] = randomBelow(40);
            emitter->tile[i] = randomBelow(2);
            emitter->length[i] = randomBelow(10) + 10;
            emitter->size[i] = randomUnit() * 10 + 5;
#else
            scaleXYZ(&emitter->direction, &emitter->direction, 0.995f);
            emitter->timer[i] = randomBelow(40);
            if (i < 5)
                emitter->tile[i] = 0;
            else
                emitter->tile[i] = 1;
            emitter->size[i] = randomUnit() * 4;
#endif
            emitter->alpha[i] = (unsigned char)(emitter->timer[i] + 120);
            ++emitter->phase[i];
#ifndef GERO_TRAILS
            if (!i)
                emitter->landed = 0;
#endif
            break;
        case 1:
#ifndef GERO_TRAILS
            if (!i)
                checkGeroGround(emitter, i);
#endif
            emitter->velocity[i].y += 0.1f;
            scaleXYZ(&emitter->velocity[i], &emitter->velocity[i], 0.98f);
            scaleXYZ(&delta, &emitter->velocity[i], 3);
#ifdef GERO_TRAILS
            for (j = 19; j > 0; --j)
                copyVector(&emitter->position[i][j], &emitter->position[i][j-1]);
#endif
            addVector(&HEAD(i), &HEAD(i), &delta);
            if (emitter->timer[i])
                --emitter->timer[i];
            else if (emitter->life > 46)
                emitter->phase[i] = 0;
#ifdef GERO_TRAILS
            if (emitter->alpha[i] >= 8)
                emitter->alpha[i] -= 8;
#else
            if (i < 5)
                emitter->size[i] += 0.5f;
            else
                emitter->size[i] += 1.5f;
            if (emitter->alpha[i] >= 2)
                emitter->alpha[i] -= 2;
#endif
            break;
        }
    }
    if (emitter->life)
        --emitter->life;
#ifdef GERO_TRAILS
    drawGeroTrails(data);
#else
    drawGeroSpray(data);
#endif
}
#undef HEAD
#undef DROP_COUNT
