// LifeC and Mystic have the same phase machine but different particle
// sizes, emission speeds and response to wind.
{
    int i;
    Vec4 offset;
    for (i = 0; i < 40; ++i) {
        switch (layer->phase[i]) {
        case 0:
            if (effect->mode == LifeStarting && effect->life > 30)
                break;
            if (effect->mode == LifeStarting && effect->life > 20) {
#ifdef MYSTIC
                offset.x = (-0.5f + randomUnit()) * 12;
                offset.y = (-0.8f + randomUnit()) * 12;
                offset.z = (-0.5f + randomUnit()) * 12;
#else
                offset.x = (-0.5f + randomUnit()) * 4;
                offset.y = (-0.9f + randomUnit()) * 4;
                offset.z = (-0.5f + randomUnit()) * 4;
#endif
                offset.w = 0;
            } else {
#ifdef MYSTIC
                offset.x = (-0.5f + randomUnit()) * 3;
                offset.y = (-0.8f + randomUnit()) * 4;
                offset.z = (-0.5f + randomUnit()) * 3;
#else
                offset.x = (-0.5f + randomUnit()) * 0.5f;
                offset.y = (-1.0f + randomUnit()) * 0.5f;
                offset.z = (-0.5f + randomUnit()) * 0.5f;
#endif
                offset.w = 0;
            }
            addVector(&layer->position[i], &effect->origin, &offset);
#ifndef MYSTIC
            if (currentStage == 6)
                scaleXYZ(&layer->velocity[i], &offset, 0.5f);
            else
#endif
                copyVector(&layer->velocity[i], &offset);
            if (effect->mode == LifeStopping)
                scaleXYZ(&layer->velocity[i], &layer->velocity[i], STOP_SPEED);
            layer->angle[i] = (-0.5f + randomUnit()) * 6.2831855f;
            layer->spin[i] = (-0.5f + randomUnit()) * 0.5f;
            if (effect->mode == LifeStarting && effect->life > 20)
                layer->size[i] = BURST_SIZE;
            else
                layer->size[i] = STEADY_SIZE;
#ifndef MYSTIC
            if (currentStage == 6)
                layer->size[i] *= 0.5f;
#endif
            layer->tile[i] = randomBelow(4);
            layer->alpha[i] = 0;
            layer->timer[i] = randomBelow(20);
            if (effect->mode == LifeStopping || effect->life < 20)
                layer->timer[i] = randomBelow(effect->life);
            ++layer->phase[i];
            break;
        case 1:
            if (effect->mode == LifeStarting)
                scaleXYZ(&layer->velocity[i], &layer->velocity[i], START_DRAG);
            else
                scaleXYZ(&layer->velocity[i], &layer->velocity[i], 0.95f);
#ifndef MYSTIC
            if (currentStage == 6)
                layer->velocity[i].y -= 0.02f;
            else
#endif
                layer->velocity[i].y -= 0.05f;
            MOVE_LIFE_PARTICLE(WIND_SCALE);
            if (effect->mode == LifeStarting)
                layer->size[i] -= START_SHRINK;
            else
                layer->size[i] -= STEADY_SHRINK;
            layer->alpha[i] = (unsigned char)(layer->timer[i] * 8);
            if (layer->timer[i])
                --layer->timer[i];
            else
                layer->phase[i] = 0;
            break;
        }
    }
}
#undef STOP_SPEED
#undef BURST_SIZE
#undef STEADY_SIZE
#undef START_DRAG
#undef WIND_SCALE
#undef START_SHRINK
#undef STEADY_SHRINK
