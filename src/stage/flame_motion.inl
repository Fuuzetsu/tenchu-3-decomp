// Each layer has eight independently timed particles. The two flame
// layers also spin and step through four texture cells. The core uses
// a single cell, and smoke expands while rising.
{
    int i;
    Vec4 offset;
    for (i = 0; i < 8; ++i) {
        switch (effect->phase[i]) {
        case 0:
            copyVector(&effect->position[i], &task->positions[index]);
#if defined(CANDLE)
            offset.x = randomUnit() + (-0.5f);
            offset.y = randomUnit() + (-1.0f);
            offset.z = randomUnit() + (-0.5f);
#elif defined(CORE)
            offset.x = (randomUnit() + (-0.5f)) * 8.0f;
            offset.y = (randomUnit() + (-0.7f)) * 3.0f;
            offset.z = (randomUnit() + (-0.5f)) * 8.0f;
#else
            offset.x = (randomUnit() + (-0.5f)) * 5.0f;
            offset.y = (randomUnit() + (-0.8f)) * 3.0f;
            offset.z = (randomUnit() + (-0.5f)) * 5.0f;
#endif
            offset.w = 0.0f;
            addVector(&effect->position[i], &effect->position[i], &offset);
#ifdef SMOKE
            effect->position[i].y -= RISE;
#endif
            effect->position[i].w = 1.0f;
            scaleXYZ(&effect->velocity[i], &offset, 0.5f);
#if !defined(SMOKE) && !defined(CORE)
            effect->angle[i] = (randomUnit() + (-0.5f)) * 3.1415927f;
            effect->spin[i] = (randomUnit() + (-0.5f)) * 0.2f;
#endif
#ifndef CORE
            effect->frame[i] = (short)randomBelow(4);
#endif
            effect->size[i] = INITIAL_SIZE;
            effect->alpha[i] = 0;
            effect->life[i] = (short)randomBelow(LIFETIME);
            ++effect->phase[i];
            break;
        case 1:
            scaleXYZ(&effect->velocity[i], &effect->velocity[i], 0.95f);
            effect->velocity[i].y -= ACCELERATION;
            addVector(&effect->position[i], &effect->position[i], &effect->velocity[i]);
            if (stageWind) {
                scaleXYZ(&offset, &stageWind->velocity, DRIFT);
                addVector(&effect->position[i], &effect->position[i], &offset);
            }
#if !defined(SMOKE) && !defined(CORE)
            effect->angle[i] = wrapAngle(effect->angle[i] + effect->spin[i]);
            if (!(effect->life[i] % 6))
                effect->frame[i] = (short)((effect->frame[i] + 1) & 3);
#endif
#ifdef SMOKE
            effect->size[i] += SIZE_STEP;
#ifdef CANDLE
            effect->alpha[i] = (unsigned char)(effect->life[i] << 1);
#else
            effect->alpha[i] = (unsigned char)effect->life[i];
#endif
#else
            effect->size[i] -= SIZE_STEP;
            effect->alpha[i] = (unsigned char)(effect->life[i] << 3);
#endif
            if (effect->life[i])
                --effect->life[i];
            else
                effect->phase[i] = 0;
            break;
        }
    }
}
#undef INITIAL_SIZE
#undef LIFETIME
#undef SIZE_STEP
#undef ACCELERATION
#undef DRIFT
#undef RISE
#undef CANDLE
#undef SMOKE
#undef CORE
