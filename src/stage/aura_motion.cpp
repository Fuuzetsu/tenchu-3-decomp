#include "enemy_aura.h"
#include "wind.h"

#define FADE_STEP 2
void stepAuraGlow(Aura *emitter, AuraLayer *effect, int joint)
#include "aura_layer.inl"
#undef FADE_STEP

#define AURA_MIST
#define FADE_STEP 6
void stepAuraMist(Aura *emitter, AuraLayer *effect, int joint)
#include "aura_layer.inl"
#undef FADE_STEP
#undef AURA_MIST

void stepAuraArcs(Aura *emitter, AuraArcs *arcs)
{
    int bolt, j;
    float angle, sinAngle, z;
    Vec4 offset;
    for (bolt = 0; bolt < 3; ++bolt) {
        switch (arcs->phase[bolt]) {
        case 0:
            if (arcs->delay[bolt]) {
                --arcs->delay[bolt];
            } else {
                angle = wrapAngle((-0.5f + randomUnit()) * 6.2831855f);
                sinAngle = sine(angle);
                z = cosine(angle);
                offset.x = 60 * sinAngle;
                offset.y = 0;
                offset.z = 60 * z;
                offset.w = 0;
                addVector(&arcs->points[bolt][0], &emitter->model->position, &offset);
                for (j = 1; j < 8; ++j) {
                    offset.x = (randomUnit() + 0.5f) * 10 * sinAngle;
                    offset.y = (-1.5f + randomUnit()) * 16;
                    offset.z = (randomUnit() + 0.5f) * 10 * z;
                    offset.w = 0;
                    addVector(&arcs->points[bolt][j], &arcs->points[bolt][j-1], &offset);
                }
                for (j = 0; j < 7; ++j)
                    arcs->alpha[bolt][j] = 200;
                arcs->alpha[bolt][7] = 0;
                arcs->life[bolt] = randomBelow(5) + 1;
                ++arcs->phase[bolt];
            }
            break;
        case 1:
            for (j = 1; j < 8; ++j) {
                offset.x = (-0.5f + randomUnit()) * 15;
                offset.y = (-0.5f + randomUnit()) * 15;
                offset.z = (-0.5f + randomUnit()) * 15;
                offset.w = 0;
                addVector(&arcs->points[bolt][j], &arcs->points[bolt][j], &offset);
            }
            if (arcs->life[bolt])
                --arcs->life[bolt];
            else {
                arcs->delay[bolt] = randomBelow(60);
                arcs->phase[bolt] = 0;
            }
            break;
        }
    }
}

void stepAuraBurst(Aura *emitter, AuraBurst *burst)
{
    int i;
    Vec4 offset;
    switch (burst->phase) {
    case 0:
        if (burst->timer) {
            --burst->timer;
        } else {
            offset.x = (-0.5f + randomUnit()) * 40;
            offset.y = (-0.5f + randomUnit()) * 40;
            offset.z = (-0.5f + randomUnit()) * 40;
            offset.w = 0;
            addVector(&burst->center, &emitter->position[randomBelow(14)], &offset);
            for (i = 0; i < 8; ++i) {
                burst->velocity[i].x = (-0.5f + randomUnit()) * 8;
                burst->velocity[i].y = (-0.5f + randomUnit()) * 8;
                burst->velocity[i].z = (-0.5f + randomUnit()) * 8;
                burst->velocity[i].w = 0;
                copyVector(&burst->segment[i][0], &burst->center);
                addVector(&burst->segment[i][1], &burst->segment[i][0], &burst->velocity[i]);
                burst->alpha[i] = 200;
                burst->life[i] = randomBelow(5) + 5;
            }
            burst->timer = 10;
            ++burst->phase;
        }
        break;
    case 1:
        if (burst->timer) {
            for (i = 0; i < 8; ++i) {
                copyVector(&burst->segment[i][0], &burst->segment[i][1]);
                addVector(&burst->segment[i][1], &burst->segment[i][1], &burst->velocity[i]);
                if (burst->life[i])
                    --burst->life[i];
            }
            --burst->timer;
        } else {
            burst->timer = randomBelow(60);
            burst->phase = 0;
        }
        break;
    }
}
