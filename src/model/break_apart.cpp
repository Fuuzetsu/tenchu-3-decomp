#include "actor_events.h"
#include "game_state.h"
#include "linkage.h"
#include "model_motion.h"
#include "settings.h"

DATA_SECTION CutRequest cutRequest = {
    {0, 0, 0, 1}, {}, {}, 0, 0x53000, 0, 1, 0
};

int requestCut(const CutRequest *request)
{
    Vec4 direction;
    switch (regionalEffectMode) {
    case 4:
        return 0;
    }
    direction.x = 0.0f;
    direction.y = 0.0f;
    direction.z = 1.0f;
    direction.w = 0.0f;
    createCutEffect(request->actor, request->model, request->joint, &direction, request->flags);
    return 0;
}

void breakModelApart(ModelLighting *model)
{
    JointPose *pose;
    if (model->modelId == 35)
        return;
    if (model->modelId != 54) {
        if (regionalEffectMode > 1)
            return;
        if (regionalEffectMode == 1 && randomBelow(100) < 40)
            return;
    }
    model->renderFlags |= 0x800;
    if (model->modelId == 54) {
        model->viewDetail[1] = 0x83;
        model->viewDetail[0] = 0x83;
        int index;
        for (index = 8; index != 31; ++index) {
            pose = &model->joints[index];
            float rotation = (3.0f - randomUnit() * 1.5f) * 0.017453292f + model->rotation.y;
            float magnitude = randomUnit() * 2.0f + 1.0f;
            copyVector(&pose->position, &pose->world.rows[3]);
            zeroVector(&pose->velocity);
            copyMatrix(&pose->current, &pose->world);
            pose->velocity.y = randomUnit() * -8.0f - 2.0f;
            pose->velocity.x = -sine(rotation) * magnitude;
            pose->velocity.z = -cosine(rotation) * magnitude;
            pose->flags &= ~JointBounced;
        }
        model->flags |= 0x80;
    } else {
        pose = &model->joints[11];
        copyVector(&pose->position, &pose->world.rows[3]);
        zeroVector(&pose->velocity);
        copyMatrix(&pose->current, &pose->world);
        pose->velocity.y = -8.0f;
        pose->velocity.x = -sine(model->rotation.y) * 2.0f;
        pose->velocity.z = -cosine(model->rotation.y) * 2.0f;
        pose->flags &= ~JointBounced;
        model->flags |= 0x80;
        if (getGameMode() == InMission) {
            cutRequest.model = model;
            cutRequest.joint = 10;
            cutRequest.actor = 0;
            requestCut(&cutRequest);
        }
    }
}
