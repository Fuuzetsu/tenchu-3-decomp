// The capture layer of Aura2 shares the motion but has no atlas or fade.
{
    int i;
    Vec4 delta;
    subtractVector(&delta, &emitter->position[joint], &emitter->previous[joint]);
    for (i = 0; i < 8; ++i) {
        switch (effect->phase[i]) {
        case 0:
            effect->position[i].x = (-0.5f + randomUnit()) * 30;
            effect->position[i].y = (-0.2f + randomUnit()) * 30;
            effect->position[i].z = (-0.5f + randomUnit()) * 30;
            effect->position[i].w = 0;
            addVector(&effect->position[i], &emitter->position[joint], &effect->position[i]);
            effect->velocity[i].x = 0;
#ifdef AURA_MIST
            effect->velocity[i].y = -randomUnit();
#else
            effect->velocity[i].y = -randomUnit() - 0.7f;
#endif
            effect->velocity[i].z = 0;
            effect->velocity[i].w = 0;
#ifdef FADE_STEP
            effect->tile[i] = randomBelow(4);
#endif
            effect->size[i] = randomUnit() * 16 + 24;
#ifdef FADE_STEP
            effect->alpha[i] = 0;
#endif
            effect->timer[i] = randomBelow(40);
            ++effect->phase[i];
            break;
        case 1:
            addVector(&effect->position[i], &effect->position[i], &effect->velocity[i]);
            if (stageWind) {
                effect->position[i].x += stageWind->velocity.x * 0.2f;
                effect->position[i].z += stageWind->velocity.z * 0.2f;
            }
            if (effect->timer[i] > 15)
                addVector(&effect->position[i], &effect->position[i], &delta);
            effect->size[i] -= 0.5f;
#ifdef FADE_STEP
            if (effect->alpha[i] < effect->timer[i] * FADE_STEP)
                effect->alpha[i] += FADE_STEP;
            else
                effect->alpha[i] = (unsigned char)(effect->timer[i] * FADE_STEP);
#endif
            if (effect->timer[i])
                --effect->timer[i];
            else if (emitter->life >= 40)
                effect->phase[i] = 0;
            break;
        }
    }
}
