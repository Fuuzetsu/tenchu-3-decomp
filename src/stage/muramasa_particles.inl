    int i;
    Vec4 offset;
    for (i = 0; i < SLOTS; ++i) {
        switch (layer->phase[i]) {
        case 0:
            if (i < SLOTS / 2) {
                scaleXYZ(&layer->position[i], &blade->reach, randomUnit() + 0.2f);
                addVector(&layer->position[i], &layer->position[i], &blade->base);
            } else {
                scaleXYZ(&layer->position[i], &blade->secondReach, randomUnit() + 0.2f);
                addVector(&layer->position[i], &layer->position[i], &blade->secondBase);
            }
            offset.x = (randomUnit() + -0.5f) * 5;
            offset.y = (randomUnit() + -1.0f) * 2;
            offset.z = (randomUnit() + -0.5f) * 5;
            offset.w = 0;
            addVector(&layer->position[i], &layer->position[i], &offset);
#ifdef FIRE_LAYER
            scaleXYZ(&layer->velocity[i], &offset, 0.5f);
            layer->angle[i] = (randomUnit() + -0.5f) * 3.1415927f;
            layer->spin[i] = (randomUnit() + -0.5f) * 0.5f;
#else
            scaleXYZ(&layer->velocity[i], &offset, 1);
#endif
            layer->life[i] = randomBelow(20);
            layer->radius[i] = 20;
#ifdef FIRE_LAYER
            layer->alpha[i] = (unsigned char)(layer->life[i] * 8);
            layer->tile[i] = randomBelow(4);
#endif
            ++layer->phase[i];
            break;
        case 1:
            scaleXYZ(&layer->velocity[i], &layer->velocity[i], 0.95f);
            layer->velocity[i].y -= 0.25f;
            if (stageWind)
                addVector(&layer->position[i], &layer->position[i], &stageWind->velocity);
            addVector(&layer->position[i], &layer->position[i], &layer->velocity[i]);
#ifdef FIRE_LAYER
            layer->angle[i] = wrapAngle(layer->angle[i] + layer->spin[i]);
#endif
            if (layer->life[i])
                --layer->life[i];
            else
                layer->phase[i] = 0;
            layer->radius[i] -= 0.4f;
#ifdef FIRE_LAYER
            if (layer->alpha[i] >= 8)
                layer->alpha[i] -= 8;
            if (!(layer->life[i] % 6))
                ++layer->tile[i];
            if (layer->tile[i] > 3)
                layer->tile[i] = 0;
#endif
        }
    }
#undef FIRE_LAYER
#undef SLOTS
