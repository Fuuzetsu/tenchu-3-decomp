#include "gero.h"
#include "model_motion.h"
#include "view.h"

GeroSpray *createGeroSpray(ModelLighting *model)
{
    GeroSpray *spray;
    int i;
    spray = (GeroSpray *)createTask(updateGeroSpray, 23000, sizeof(GeroSpray), "GeroA");
    if (spray) {
        spray->alternate = drawGeroSpray;
        spray->model = model;
        spray->direction.x = 0;
        spray->direction.y = 0;
        spray->direction.z = 1;
        spray->direction.w = 0;
        spray->life = 66;
        for (i = 0; i < 20; ++i)
            spray->phase[i] = 0;
        spray->landed = 0;
    }
    createGeroTrails(model);
    return spray;
}

GeroTrails *createGeroTrails(ModelLighting *model)
{
    GeroTrails *emitter;
    int i;
    emitter = (GeroTrails *)createTask(updateGeroTrails, 23000, sizeof(GeroTrails), "Gero2");
    if (emitter) {
        emitter->alternate = drawGeroTrails;
        emitter->model = model;
        emitter->direction.x = 0;
        emitter->direction.y = 0;
        emitter->direction.z = 1.6f;
        emitter->direction.w = 0;
        emitter->life = 66;
        for (i = 0; i < 5; ++i)
            emitter->phase[i] = 0;
    }
    return emitter;
}

#define DROP_COUNT 20
void updateGeroSpray(void *data)
#include "gero_motion.inl"

#define GERO_TRAILS
#define DROP_COUNT 5
void updateGeroTrails(void *data)
#include "gero_motion.inl"
#undef GERO_TRAILS
