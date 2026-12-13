#include "bleed.h"

void stepBleedStrip(Bleed *emitter, BleedStrip *strip)
{
    int i;
    Vec4 delta;
    switch (strip->phase) {
    case 0:
        strip->offset.x = (-0.5f + randomUnit()) * 10;
        strip->offset.y = (-0.5f + randomUnit()) * 10;
        strip->offset.z = (-0.5f + randomUnit()) * 10;
        strip->offset.w = 0;
        for (i = 0; i < 4; ++i)
            addVector(&strip->corners[i], &emitter->position, &strip->offset);
        scaleXYZ(&delta, &strip->offset, 0.05f);
        scaleXYZ(&strip->velocity, &emitter->direction, (randomUnit() + 2) * 3);
        addVector(&strip->velocity, &strip->velocity, &delta);
        if (emitter->flags & 5)
            scaleXYZ(&strip->velocity, &strip->velocity, 0.4f);
        strip->alpha = 0;
        strip->timer = 15;
        ++strip->phase;
        break;
    case 1:
        strip->velocity.y += 0.1f;
        addVector(&strip->corners[2], &strip->corners[2], &strip->velocity);
        addVector(&strip->corners[3], &strip->corners[3], &strip->velocity);
        for (i = 0; i < 2; ++i)
            addVector(&strip->corners[i], &emitter->position, &strip->offset);
        strip->alpha = 80;
        if (strip->timer)
            --strip->timer;
        else if (emitter->life > 40)
            strip->phase = 0;
        break;
    }
}

void stepBleedDrops(Bleed *emitter, BleedDrops *drops)
{
    int i;
    Vec4 delta;
    for (i = 0; i < 10; ++i) {
        switch (drops->phase[i]) {
        case 0:
            delta.x = (-0.5f + randomUnit()) * 10;
            delta.y = (-0.5f + randomUnit()) * 10;
            delta.z = (-0.5f + randomUnit()) * 10;
            delta.w = 0;
            addVector(&drops->position[i], &emitter->position, &delta);
            scaleXYZ(&delta, &delta, 0.1f);
            addVector(&drops->velocity[i], &emitter->direction, &delta);
            scaleXYZ(&drops->velocity[i], &drops->velocity[i], (randomUnit() + 2) * 3);
            if (emitter->flags & 5)
                scaleXYZ(&drops->velocity[i], &drops->velocity[i], 0.4f);
            drops->tile[i] = 0;
            drops->size[i] = randomUnit() * 5 + 5;
            drops->alpha[i] = 80;
            drops->timer[i] = randomBelow(40);
            ++drops->phase[i];
            break;
        case 1:
            drops->velocity[i].y += 0.15f;
            scaleXYZ(&drops->velocity[i], &drops->velocity[i], 0.95f);
            addVector(&drops->position[i], &drops->position[i], &drops->velocity[i]);
            if (drops->timer[i] % 10 == 0 && drops->tile[i] < 3)
                ++drops->tile[i];
            drops->size[i] += 0.1f;
            if (drops->timer[i])
                --drops->timer[i];
            else if (emitter->life > 40)
                drops->phase[i] = 0;
            break;
        }
    }
}
