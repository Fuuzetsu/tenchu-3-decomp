#ifdef DEATH_AURA
#define HEIGHT_BIAS -0.8f
#else
#define HEIGHT_BIAS -0.5f
#endif
#define CLOUD_OFFSET(scale) \
    delta.x = (randomUnit() + -0.5f) * scale; \
    delta.y = (randomUnit() + HEIGHT_BIAS) * scale; \
    delta.z = (randomUnit() + -0.5f) * scale; \
    delta.w = 0
    int i;
    Vec4 delta;
    for (i = 0; i < 8; ++i) {
        switch (layer->phase[i]) {
        case 0:
            if (index < 4) {
                CLOUD_OFFSET(30);
            } else {
                CLOUD_OFFSET(20);
            }
            addVector(&layer->position[i], &effect->center[index], &delta);
#ifdef DEATH_AURA
            scaleXYZ(&layer->velocity[i], &delta, 0.1f);
#else
            layer->velocity[i].x = (randomUnit() + -0.5f) * 1;
            layer->velocity[i].y = (randomUnit() + -0.7f) * 0.5f;
            layer->velocity[i].z = (randomUnit() + -0.5f) * 1;
            layer->velocity[i].w = 0;
#endif
            if (index < 4)
                layer->size[i] = randomUnit() * 20 + 10;
            else
                layer->size[i] = randomUnit() * 15 + 7;
            layer->tile[i] = (short)randomBelow(4);
            layer->timer[i] = (short)randomBelow(duration);
            ++layer->phase[i];
            break;
        case 1:
#ifdef DEATH_AURA
            layer->velocity[i].y -= 0.05f;
#endif
            addVector(&layer->position[i], &layer->position[i], &layer->velocity[i]);
            if (stageWind) {
                scaleXYZ(&delta, &stageWind->velocity, 0.5f);
                addVector(&layer->position[i], &layer->position[i], &delta);
            }
#ifdef DEATH_AURA
            if (!(layer->timer[i] % 5))
                layer->tile[i] = (short)((layer->tile[i] + 1) & 3);
#endif
            layer->size[i] += 0.5f;
            layer->alpha[i] = (unsigned char)(layer->timer[i] * 2);
            if (layer->timer[i])
                --layer->timer[i];
            else if (effect->remaining[index] >= duration)
                layer->phase[i] = 0;
        }
    }
#undef DEATH_AURA
#undef CLOUD_OFFSET
#undef HEIGHT_BIAS
