#include "blood_effects.h"
#include "effect_surface.h"
#include "frame_effects.h"
#include "send_effect.h"

void createCutEffect(Actor *actor, ModelLighting *model, unsigned short joint, Vec4 *direction, short flags)
{
    CutSpray *spray;
    int drop;
    if (!bloodEffectMode())
        return;
    if (!modelHasCutSound(model->modelId))
        return;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 0;
        if (actor)
            event.option = effectActorId(actor);
        else
            event.option = effectModelId(model);
        packEffectDirection(event.value, direction);
        event.value[3] = joint;
        event.value[4] = flags;
        recordEffect(&event, 1);
    }
    spray = (CutSpray *)createTask(updateCutSpray, 23000, sizeof(CutSpray), "kiriti");
    if (spray) {
        spray->alternate = drawCutSpray;
        if (flags & 8)
            spray->group = 3;
        else
            spray->group = 17;
        spray->actor = actor;
        spray->model = model;
        spray->joint = joint;
        spray->flags = flags;
        normalizedVector(&spray->direction, direction);
        if (flags)
            scaleXYZ(&spray->direction, &spray->direction, 1.6f);
        spray->direction.w = 0;
        if (flags & 1)
            spray->life = 600;
        else if (flags & 2)
            spray->life = 240;
        else
            spray->life = 600;
        for (drop = 0; drop < 40; ++drop)
            spray->phase[drop] = 0;
        spray->landed = 0;
    }
    createCutStreams(model, joint, direction, flags);
}

void createForwardCut(Actor *actor, ModelLighting *model, unsigned short joint, short flags)
{
    Vec4 direction;
    direction.x = 0;
    direction.y = 0;
    direction.z = 1;
    direction.w = 0;
    createCutEffect(actor, model, joint, &direction, flags);
}

Task *createCutStreams(ModelLighting *model, unsigned short joint, const Vec4 *direction, short flags)
{
    CutStreams *spray;
    int drop;
    if (!bloodEffectMode())
        return 0;
    spray = (CutStreams *)createTask(updateCutStreams, 23000, sizeof(CutStreams), "kiri2");
    if (spray) {
        spray->alternate = drawCutStreams;
        if (flags & 8)
            spray->group = 3;
        else
            spray->group = 17;
        spray->model = model;
        spray->joint = joint;
        spray->flags = flags;
        normalizedVector(&spray->direction, direction);
        if (flags)
            scaleXYZ(&spray->direction, &spray->direction, 1.6f);
        spray->direction.w = 0;
        if (flags & 1)
            spray->life = 600;
        else if (flags & 2)
            spray->life = 240;
        else
            spray->life = 600;
        for (drop = 0; drop < 5; ++drop)
            spray->phase[drop] = 0;
        spray->unknown112 = 0;
    }
    return spray;
}

void checkSprayContact(CutSpray *spray, int drop)
{
    CollisionBody body;
    CollisionResult hit;
    int result;
    Vec4 normal;
    float height;

    if (spray->timer[drop] > 0 && spray->flags != 4 && !spray->landed) {
        copyVector(&body.position, &spray->position[drop]);
        body.radius = 40;
        result = traceBody(&body, &spray->velocity[drop], &hit, 0x40000, 0x200050);
        if (result) {
            normal.x = FLOAT_COMPONENT(hit.face.normal.x);
            normal.y = FLOAT_COMPONENT(hit.face.normal.y);
            normal.z = FLOAT_COMPONENT(hit.face.normal.z);
            normal.w = 1;
            height = effectClearance(&spray->position[0], body.radius);
            addBloodMark(&hit.point, &normal, height, BloodWall);
        } else {
            result = traceEffectGround(&height, spray->position[drop].x, spray->position[drop].y + 50,
                                        spray->position[drop].z, &normal);
            if (spray->position[drop].y > height)
                result = 0;
            if (result && !spray->landed) {
                spray->position[drop].x = spray->position[drop].x;
                spray->position[drop].y = height - 3;
                spray->position[drop].z = spray->position[drop].z;
                spray->position[drop].w = spray->position[drop].w;
                addBloodMark(&spray->position[drop], &normal, height, BloodGround);
                spray->landed = 1;
            }
        }
    }
}
