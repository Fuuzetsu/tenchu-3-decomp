// Each sampled joint emits six particles. Only the first bright particle
// to move after a new sample picks up a quarter of the joint displacement.
void RESET(JointFlames *fire, int index, int joint, int restart)
{
    if (!restart && !index)
        copyVector(&fire->previous[joint], &fire->center[joint]);
    copyVector(&fire->position[joint][index], &fire->center[joint]);
    fire->position[joint][index].x += (randomUnit() + -0.5f) * 20;
    fire->position[joint][index].z += (randomUnit() + -0.5f) * 20;
    fire->velocity[joint][index].x = 0;
    fire->velocity[joint][index].y = -randomUnit() - 3;
    fire->velocity[joint][index].z = 0;
    fire->velocity[joint][index].w = 0;
    fire->size[joint][index] = randomUnit() * 10 + 18;
    if (!restart)
        fire->alpha[joint][index] = (unsigned char)randomBelow(236);
    else
        fire->alpha[joint][index] = (unsigned char)(randomBelow(16) + 100);
}

void MOVE(JointFlames *fire, int index, int joint)
{
    Vec4 delta;
    fire->velocity[joint][index].y += 0.05f;
    fire->velocity[joint][index].x += (randomUnit() + -0.5f) * 1.5f;
    fire->velocity[joint][index].z += (randomUnit() + -0.5f) * 1.5f;
    addVector(&fire->position[joint][index], &fire->position[joint][index], &fire->velocity[joint][index]);
    if (fire->alpha[joint][index] > 48 && fire->alpha[joint][index] < 239) {
        subtractVector(&delta, &fire->center[joint], &fire->previous[joint]);
        scaleXYZ(&delta, &delta, 0.25f);
        addVector(&fire->position[joint][index], &fire->position[joint][index], &delta);
        copyVector(&fire->previous[joint], &fire->center[joint]);
    }
    if (fire->alpha[joint][index] >= 8)
        fire->alpha[joint][index] -= 8;
#ifndef WARP
    else
        fire->alpha[joint][index] = 0;
#endif
}

void UPDATE(void *task)
{
    JointFlames *flame = (JointFlames *)task;
    int joint, index;
    Vec4 lightColor;
#ifndef WARP
    float shade;
#endif
    if ((stageSignals & EndStage) || !flame->life || (flame->model->renderFlags & 0x400)) {
#ifndef WARP
        flame->model->lightScale.x = 128;
        flame->model->lightScale.y = 128;
        flame->model->lightScale.z = 128;
        flame->model->lightScale.w = 128;
#endif
        destroyTask((Task *)task);
        return;
    }
    if (!(flame->life % 5)) {
        if (flame->jointCount == 1)
            jointPosition(&flame->center[0], flame->model, 11);
        else {
            for (joint = 0; joint < flame->jointCount; ++joint) {
                jointPosition(&flame->center[joint], flame->model, JOINTS[joint]);
                flame->center[joint].y -= 5;
            }
        }
    }
    switch (flame->phase) {
    case 0:
        for (joint = 0; joint < flame->jointCount; ++joint) {
            for (index = 0; index < 6; ++index)
                RESET(flame, index, joint, 0);
        }
        ++flame->phase;
        break;
    case 1:
        for (joint = 0; joint < flame->jointCount; ++joint) {
            for (index = 0; index < 6; ++index) {
                if (flame->life > 12 && flame->alpha[joint][index] < 8)
                    RESET(flame, index, joint, 1);
                MOVE(flame, index, joint);
            }
        }
        DRAW(task);
        break;
    }
    if (flame->life)
        --flame->life;
#ifdef WARP
    lightColor.x = 1;
    lightColor.y = 1;
    lightColor.z = 1.5f;
    lightColor.w = 1;
#else
    if (flame->life < 12) {
        shade = (12 - flame->life) * 8.0f + 32;
        flame->model->lightScale.x = FLOAT_COMPONENT(shade);
        flame->model->lightScale.y = FLOAT_COMPONENT(shade);
        flame->model->lightScale.z = FLOAT_COMPONENT(shade);
        flame->model->lightScale.w = 128;
    }
    lightColor.x = 0.617f;
    lightColor.y = 0.078f;
    lightColor.z = 0;
    lightColor.w = 0.5f;
#endif
    addDynamicLight(&flame->center[0], &lightColor, 200, 1, 0);
}

#undef UPDATE
#undef RESET
#undef MOVE
#undef JOINTS
#undef DRAW
#undef WARP
