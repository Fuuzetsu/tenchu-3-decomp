void UPDATE_GROUP(Karyu *effect, PARTICLE_GROUP *group, int arm)
{
    int i;
    Vec4 delta;
    if (positionIsActive(&effect->points[arm])) {
        for (i = 0; i < GROUP_SIZE; ++i) {
            switch (group->phase[i]) {
            case 0:
#ifdef KARYU_SMOKE
                if (i % 8 < 4)
                    copyVector(&group->position[i], &effect->points[arm]);
                else
                    copyVector(&group->position[i], &effect->center);
                delta.x = (randomUnit() + -0.5f) * 5;
                delta.y = (randomUnit() + -0.8f) * 4;
                delta.z = (randomUnit() + -0.5f) * 5;
                delta.w = 0;
                addVector(&group->position[i], &group->position[i], &delta);
                scaleXYZ(&group->velocity[i], &delta, 0.5f);
                if (effect->life > 70)
                    scaleXYZ(&group->velocity[i], &group->velocity[i], 6);
                group->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
                group->spin[i] = (randomUnit() + -0.5f) * 0.2f;
                group->remaining[i] = (short)randomBelow(80);
                group->size[i] = (130 - distanceXYZ(&effect->points[arm], &effect->center) * 0.08f)
                    * group->remaining[i] / 80;
                group->alpha[i] = (unsigned char)group->remaining[i];
                group->tile[i] = (short)randomBelow(4);
                if (i < 8 && effect->life < 90)
                    ++group->phase[i];
                if (i >= 8 && effect->life < 75)
                    ++group->phase[i];
#else
                copyVector(&group->position[i], &effect->points[arm]);
                delta.x = (randomUnit() + -0.5f) * 5;
                delta.y = (randomUnit() + -1.0f) * 2;
                delta.z = (randomUnit() + -0.5f) * 5;
                delta.w = 0;
                addVector(&group->position[i], &group->position[i], &delta);
                scaleXYZ(&group->velocity[i], &delta, 0.5f);
                if (effect->life > 100)
                    scaleXYZ(&group->velocity[i], &group->velocity[i], 6);
                group->angle[i] = (randomUnit() + -0.5f) * 3.1415927f;
                group->spin[i] = (randomUnit() + -0.5f) * 0.5f;
                group->remaining[i] = (short)randomBelow(40);
                group->size[i] = (100 - distanceXYZ(&effect->points[arm], &effect->center) * 0.08f)
                    * group->remaining[i] / 40;
                group->alpha[i] = (unsigned char)(group->remaining[i] * 4);
                group->tile[i] = (short)randomBelow(4);
                ++group->phase[i];
#endif
                break;
            case 1:
                scaleXYZ(&group->velocity[i], &group->velocity[i], 0.95f);
#ifdef KARYU_SMOKE
                group->velocity[i].y -= 0.2f;
#else
                group->velocity[i].y -= 0.25f;
#endif
                if (stageWind)
                    addVector(&group->position[i], &group->position[i], &stageWind->velocity);
                addVector(&group->position[i], &group->position[i], &group->velocity[i]);
                group->angle[i] = wrapAngle(group->angle[i] + group->spin[i]);
                if (group->remaining[i])
                    --group->remaining[i];
#ifdef KARYU_SMOKE
                else if (effect->life >= 110)
                    group->phase[i] = 0;
                group->size[i] += 1;
                if (group->alpha[i] >= 1)
                    group->alpha[i] -= 1;
                if (i < 8 && group->alpha[i] >= 1)
                    group->alpha[i] -= 1;
#else
                else if (effect->life >= 40)
                    group->phase[i] = 0;
                if (effect->life > 95)
                    group->size[i] -= 0.4f;
                else
                    group->size[i] *= 0.97f;
                if (group->alpha[i] >= 4)
                    group->alpha[i] -= 4;
                if (group->remaining[i] < 13 && group->alpha[i] >= 2)
                    group->alpha[i] -= 2;
#endif
                if (!(group->remaining[i] % 6))
                    ++group->tile[i];
                if (group->tile[i] > 3)
                    group->tile[i] = 0;
            }
        }
        DRAW_GROUP(effect, group, arm);
    }
}

void DRAW_GROUP(Karyu *effect, PARTICLE_GROUP *group, int arm)
{
    int numScreens = 1, screen;
    if (positionIsActive(&effect->points[arm])) {
        if (gameFlags & SplitScreen)
            numScreens = 2;
        for (screen = 0; screen < numScreens; ++screen)
            RENDER_GROUP(group, screen);
    }
}

#undef PARTICLE_GROUP
#undef UPDATE_GROUP
#undef DRAW_GROUP
#undef RENDER_GROUP
#undef GROUP_SIZE
