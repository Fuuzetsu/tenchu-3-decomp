#include "effect_surface.h"
#include "send_effect.h"
#include "wire_effect.h"

Task *createWireEffect(Vec4 *position, Vec4 *axis, ModelLighting *model)
{
    WireCloud *mist;
    int slot;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 5;
        event.option = effectModelId(model);
        packEffectPosition(event.value, position);
        recordEffect(&event, 0);
    }
    mist = (WireCloud *)createTask(updateWireEffect, 23000, sizeof(WireCloud), "EFwire");
    if (mist) {
        mist->alternate = drawWireCloud;
        mist->group = 17;
        copyVector(&mist->origin, position);
        copyVector(&mist->axis, axis);
        mist->model = model;
        mist->timer = 50;
        for (slot = 0; slot < 20; ++slot)
            mist->phase[slot] = 0;
    }
    createWireBurst(position, model);
    return mist;
}

WireCloud *createWireBurst(Vec4 *position, ModelLighting *model)
{
    WireCloud *mist = (WireCloud *)createTask(updateWireBurst, 23000, sizeof(WireCloud), "EFwrb");
    int slot;
    if (mist) {
        mist->alternate = drawWireCloud;
        mist->group = 17;
        copyVector(&mist->origin, position);
        mist->model = model;
        mist->timer = 50;
        for (slot = 0; slot < 20; ++slot)
            mist->phase[slot] = 0;
    }
    return mist;
}

#define WALL_PLANE
#include "wire_particles.inl"
#undef WALL_PLANE
#include "wire_particles.inl"
