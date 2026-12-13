PortraitFlame *START_LAYER(const Vec4 *origin, float width, int count)
{
    PortraitFlame *current = (PortraitFlame *)createTask(UPDATE_LAYER, LAYER_PRIORITY, sizeof(PortraitFlame), "lifeF");
    int i;
    current->alternate = DRAW_LAYER;
    for (i = 0; i < 500; ++i)
        current->active[i] = 0;
    copyVector(&current->origin, origin);
    current->origin.w = 1;
    current->burst = 15;
    current->color = LAYER_COLOR;
    current->width = width;
    current->count = count;
    return current;
}

void UPDATE_LAYER(void *data)
{
    PortraitFlame *current = (PortraitFlame *)data;
    int i;
    Vec4 offset;
    if (stageSignals & 1) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < current->count; ++i) {
        switch (current->active[i]) {
        case 0:
            if (current->burst > 15)
                break;
            copyVector(&current->position[i], &current->origin);
            if (current->burst > 9) {
                offset.x = (randomUnit() - .5f) * (current->width * 1.13f);
                offset.y = (randomUnit() - .1f) * 1;
                offset.z = 0;
                offset.w = 0;
                addVector(&current->position[i], &current->position[i], &offset);
                offset.x = (randomUnit() - .5f) * 1;
                offset.y = (randomUnit() - .8f) * 1;
                offset.z = 0;
                offset.w = 0;
            } else {
                offset.x = (randomUnit() - .5f) * current->width;
                offset.y = (randomUnit() - 1) * 1;
                offset.z = 0;
                offset.w = 0;
                addVector(&current->position[i], &current->position[i], &offset);
                offset.x = (randomUnit() - .5f) * 1;
                offset.y = (randomUnit() - .1f) * 1;
                offset.z = 0;
                offset.w = 0;
            }
            if (current->burst)
                scaleXYZ(&current->velocity[i], &offset, 1.5f);
            else
                scaleXYZ(&current->velocity[i], &offset, .5f);
#if HAZE
            current->angle[i] = 0;
            current->spin[i] = 0;
#else
            current->angle[i] = (randomUnit() - .5f) * 3.14159265f;
            current->spin[i] = (randomUnit() - .5f) * .5f;
#endif
            current->life[i] = randomBelow(30);
            if (current->burst)
                current->size[i] = 8;
            else
                current->size[i] = 4;
            if (current->burst)
                current->alpha[i] = randomBelow(240);
            else
                current->alpha[i] = current->life[i] << 3;
            current->tile[i] = randomBelow(4);
            ++current->active[i];
            break;
        case 1:
            if (current->burst)
                scaleXYZ(&current->velocity[i], &current->velocity[i], .8f);
            else
                scaleXYZ(&current->velocity[i], &current->velocity[i], .95f);
            current->velocity[i].y -= .05f;
            addVector(&current->position[i], &current->position[i], &stageWind->velocity);
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
#if HAZE
            // The distortion layer intentionally applies velocity twice.
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
#else
            current->angle[i] = wrapAngle(current->angle[i] + current->spin[i]);
#endif
            if (current->life[i])
                --current->life[i];
            else
                current->active[i] = 0;
#if !HAZE
            if (current->burst)
                current->size[i] -= .4f;
            else
                current->size[i] -= .08f;
            if (current->alpha[i] >= 8)
                current->alpha[i] -= 8;
#endif
            if (!(current->life[i] % 6))
                ++current->tile[i];
            if (current->tile[i] > 3)
                current->tile[i] = 0;
        }
    }
    DRAW_LAYER(data);
    if (current->burst)
        --current->burst;
}

void DRAW_LAYER(void *data)
{
    PortraitFlame *current = (PortraitFlame *)data;
    int i;
    if (current->burst > 15)
        return;
    // All slots advance the random stream. Only the first half are submitted.
    for (i = 0; i < current->count / 2; ++i)
        DRAW_PARTICLE(current, i);
}
