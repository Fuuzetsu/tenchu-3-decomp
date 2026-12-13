#include "sinm.h"
#include "send_effect.h"

#define NEW_SINM() ((SinmEffect *)createTask(updateSinm, 23000, sizeof(SinmEffect), "efSINM"))
#define INIT_SINM(variant) \
    emitter->alternate = drawSinm; \
    emitter->group = 17; \
    copyVector(&emitter->center, position); \
    emitter->stop = 0; \
    emitter->phase = 0; \
    emitter->color = variant

Task *createSinm(Vec4 *position)
{
    SinmEffect *emitter;
    RECORD_POINT_EFFECT(27, position);
    emitter = NEW_SINM();
    if (emitter) {
        INIT_SINM(SinmBlue);
    }
    return emitter;
}

Task *createVioletSinm(Vec4 *position)
{
    SinmEffect *emitter = (SinmEffect *)createSinm(position);
    emitter->color = SinmViolet;
    return emitter;
}

Task *attachSinm(Vec4 *position, ModelLighting *model, int duration, Task **linked)
{
    SinmEffect *emitter;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 28;
        event.option = effectModelId(model);
        packEffectPosition(event.value, position);
        event.value[3] = (short)duration;
        recordEffect(&event, 1);
    }
    emitter = NEW_SINM();
    if (emitter) {
        INIT_SINM(SinmRed);
        if (!*linked) {
            emitter->aura = createRedAura(model, duration);
            emitter->aura->delay = 70;
            *linked = emitter->aura;
        } else {
            emitter->aura = (PowerAura *)*linked;
            emitter->aura->life = (short)(duration + 70);
            emitter->aura->delay = 0;
        }
    }
    return emitter;
}

Task *attachGoldSinm(Vec4 *position, ModelLighting *model, int duration, Task **linked)
{
    SinmEffect *emitter;
    emitter = NEW_SINM();
    if (emitter) {
        INIT_SINM(SinmGold);
        if (!*linked) {
            emitter->aura = createGoldAura(model, duration);
            emitter->aura->delay = 70;
            *linked = emitter->aura;
        }
    }
    return emitter;
}
