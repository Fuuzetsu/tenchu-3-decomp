#include "ayame_scene.h"
#include "linkage.h"

struct WavePreset {
    int length;
    float amplitude;
    int period, speed;
    float decay;
};

DATA_SECTION WavePreset flowerWaves[8] = {
    {1024, 4.2f, 40, 4, 0.00076f},
    {1024, 3.44f, 40, 4, 0.00076f},
    {1024, 2.82f, 40, 4, 0.00076f},
    {1024, 2.12f, 40, 4, 0.00076f},
    {1024, 5.499f, 40, 5, 0.00256f},
    {1024, 4.2f, 40, 4, 0.00076f},
    {1024, 4.2f, 40, 4, 0.00216f},
    {600, 3.316992f, 27, 3, 0.00032f},
};

FlowerWave *queueFlowerWave(Flower *flower, AyameScene *scene, int preset, int delay, int follow)
{
    FlowerWave *wave = (FlowerWave *)createTask(updateFlowerWave, 0x1500, sizeof(FlowerWave), "wave0");
    wave->step = 0;
    wave->flower = flower;
    wave->scene = scene;
    wave->preset = preset;
    wave->follow = follow;
    wave->delay = delay;
    wave->x = flower->position.x;
    wave->z = flower->position.z;
    return wave;
}

void updateFlowerWave(void *task)
{
    FlowerWave *drop = (FlowerWave *)task;
    Flower *object = drop->flower;
    AyameScene *owner = drop->scene;
    WavePreset *spec;
    int cellX, cellY;
    if (owner->finished) {
        destroyTask(drop);
        return;
    }

    switch (drop->step) {
    case 0:
        --drop->delay;
        if (drop->delay > 0)
            break;
        ++drop->step;
    case 1:
        if (drop->follow) {
            drop->x = object->position.x;
            drop->z = object->position.z;
        }
        cellX = (int)(drop->x / 4.0f) + 32;
        cellY = -(int)(drop->z / 4.0f) + 32;
        if ((cellX & ~63) || (cellY & ~63)) {
            ++drop->step;
            break;
        }
        owner->splash.column = cellX;
        owner->splash.row = cellY;
        spec = &flowerWaves[drop->preset];
        owner->splash.length = spec->length;
        owner->splash.amplitude = spec->amplitude;
        owner->splash.period = spec->period;
        owner->splash.speed = spec->speed;
        owner->splash.decay = spec->decay;
        owner->flags |= RequestSplash;
        ++drop->step;
        break;
    case 2:
        destroyTask(drop);
    }
}
