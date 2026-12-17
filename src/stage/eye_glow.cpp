#include "eye_glow.h"
#include "linkage.h"
#include "model_motion.h"
#include "screen.h"
#include "view.h"

DATA_SECTION Vec4 eyeOffsets[5][2] = {
    {{-4.0188f, -4.1418f, -9.7693f, 0}, {4.0188f, -4.1418f, -9.7693f, 0}},
    {{-4.7741f, -2.7381f, -15.9431f, 0}, {4.7741f, -2.7381f, -15.9431f, 0}},
    {{-3.8f, -1.5f, -12, 0}, {3.8f, -1.5f, -12, 0}},
    {{-3.7f, -3.2f, -8, 0}, {3.7f, -3.2f, -8, 0}},
    {{-3.3f, -2.6f, -13.2f, 0}, {3.3f, -2.6f, -13.2f, 0}}
};

EyeGlow *createEyeEffect(ModelLighting *model, float *health)
{
    EyeGlow *current = (EyeGlow *)createTask(updateEyeGlow, 23000, sizeof(EyeGlow), "eyes");
    if (current) {
        current->alternate = drawEyeGlow;
        current->group = 17;
        current->model = model;
        current->stop = 0;
        current->health = health;
        current->phase = 0;
    }
    return current;
}

void updateEyeGlow(void *data)
{
    EyeGlow *current = (EyeGlow *)data;
    int i;
    if ((stageSignals & EndStage) || current->stop || (current->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        locateEyes(current);
        for (i = 1; i < 4; ++i) {
            copyVector(&current->history[0][i], &current->history[0][0]);
            copyVector(&current->history[1][i], &current->history[1][0]);
        }
        for (i = 0; i < 4; ++i)
            current->alpha[i] = (unsigned char)((4 - i) * 10);
        current->intensity = 0;
        current->step = 1;
        ++current->phase;
        break;
    case 1:
        for (i = 3; i > 0; --i) {
            copyVector(&current->history[0][i], &current->history[0][i - 1]);
            copyVector(&current->history[1][i], &current->history[1][i - 1]);
        }
        locateEyes(current);
        for (i = 0; i < 4; ++i)
            current->alpha[i] = (unsigned char)truncateFloat((4 - i) * 20 * (current->intensity / 2.0f));
        current->intensity += current->step;
        if (current->intensity >= 2)
            current->step = -1;
        if (current->intensity <= 0)
            current->step = 1;
        drawEyeGlow(data);
    }
}

#define PLACE_EYE(pair, side) \
    translateMatrix(&eye, &identity, &eyeOffsets[pair][side]); \
    multiplyMatrices(&eye, &head, &eye); \
    applyMatrix(&eyes->history[side][0], &eye, &offset)

void locateEyes(EyeGlow *eyes)
{
    Matrix4 eye;
    Vec4 offset;
    Matrix4 head;
    setOrigin(&offset);
    attachmentMatrix(&head, eyes->model, 11, 0);
    switch (eyes->model->modelId) {
    case 42:
        PLACE_EYE(1, 0);
        PLACE_EYE(1, 1);
        break;
    case 53:
        PLACE_EYE(2, 0);
        PLACE_EYE(2, 1);
        break;
    case 18:
        PLACE_EYE(3, 0);
        PLACE_EYE(3, 1);
        break;
    case 31:
        PLACE_EYE(4, 0);
        PLACE_EYE(4, 1);
        break;
    default:
        PLACE_EYE(0, 0);
        PLACE_EYE(0, 1);
    }
}

void drawEyeGlow(void *data)
{
    EyeGlow *current = (EyeGlow *)data;
    int count = 1, i;
    if (!current->phase)
        return;
    if (*current->health < 1)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderEyeGlow(current, i);
}
