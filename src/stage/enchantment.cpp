#include "enchantment.h"
#include "mission_event.h"
#include "tracked_packet.h"

#define INIT_SPARKS(duration) \
    emitter->time = duration; \
    emitter->mode = EnchantGrowing; \
    for (i = 0; i < 40; ++i) \
        emitter->sparks.phase[i] = 0; \
    for (i = 0; i < 10; ++i) \
        emitter->arcs.phase[i] = 0

#define CREATE_GLOWS() \
    emitter->inner = createSphereGlow(&emitter->center, 0, 0x20604050, 0); \
    emitter->outer = createSphereGlow(&emitter->center, 0, 0x10604050, 0)

#define STOP_ENCHANTMENT() \
    if (emitter->inner) \
        emitter->inner->stop = 1; \
    if (emitter->outer) \
        emitter->outer->stop = 1; \
    destroyTask((Task *)data); \
    return

Enchantment *createEnchantment(ModelLighting *model, short joint)
{
    Enchantment *emitter = (Enchantment *)createTask(updateEnchantment, 23000, sizeof(Enchantment), "Encha");
    int i;
    if (emitter) {
        emitter->alternate = drawEnchantment;
        emitter->group = 17;
        emitter->model = model;
        emitter->joint = joint;
        INIT_SPARKS(60);
        jointPosition(&emitter->center, emitter->model, emitter->joint);
        CREATE_GLOWS();
    }
    return emitter;
}

void changeEnchantment(Enchantment *effect, short mode)
{
    effect->mode = mode;
    effect->time = 60;
}

void updateEnchantment(void *data)
{
    Enchantment *emitter = (Enchantment *)data;
    if ((stageSignals & EndStage) || (emitter->mode == EnchantFading && !emitter->time) ||
        (currentStage == 6 && !(missionFlags & SceneRunning)) || (emitter->model->renderFlags & 0x400)) {
        STOP_ENCHANTMENT();
    }
    jointPosition(&emitter->center, emitter->model, emitter->joint);
    enum { duration = 60 };
#include "enchant_step.inl"
}

Task *createEnchant(Vec4 *position)
{
    Enchantment *emitter = (Enchantment *)createTask(updateEnchant, 23000, sizeof(Enchantment), "Encha");
    int i;
    if (emitter) {
        emitter->alternate = drawEnchantment;
        emitter->group = 17;
        emitter->source = position;
        INIT_SPARKS(30);
        copyVector(&emitter->center, emitter->source);
        CREATE_GLOWS();
        START_TRACKING(98, emitter);
    } else {
        // As in the fuse effect, the failure branch writes through null.
        emitter->id = 255;
    }
    return emitter;
}

void changeEnchant(Enchantment *effect, short mode)
{
    effect->mode = mode;
    effect->time = 30;
    END_TRACKING(101, effect);
}

void updateEnchant(void *data)
{
    Enchantment *emitter = (Enchantment *)data;
    if ((stageSignals & EndStage) || (emitter->mode == EnchantFading && !emitter->time)) {
        STOP_ENCHANTMENT();
    }
    if (onlineSessionActive() && emitter->mode != EnchantFading) {
        if (isSessionHost()) {
            RECORD_TRACKED_POINT(99, emitter->id, emitter->source);
        } else if (!recordedTimers[emitter->id]) {
            emitter->mode = EnchantFading;
            emitter->time = 30;
        }
    }
    copyVector(&emitter->center, emitter->source);
    enum { duration = 30 };
#include "enchant_step.inl"
}

void drawEnchantment(void *data)
{
    Enchantment *emitter = (Enchantment *)data;
    drawEnchantSparks(emitter, &emitter->sparks);
    drawEnchantArcs(emitter, &emitter->arcs);
}
