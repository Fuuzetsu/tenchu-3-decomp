#include "model_motion.h"

int motionCount(const unsigned char *bank)
{
    return ((const int *)bank)[1];
}

void Model::selectMotion(int index)
{
    // Index 2 is the first offset after the tag and count.
    index -= 2;
    if (motionCount(animation) <= index || index < 0)
        return;
    if (animation) {
        if (blendEnabled)
            blending = 1;
        motionIndex = index;
        frame = 0;
        time = 0.0f;
        ended = 0;
        if (blendFrames == 1)
            blendTime = 0.5f;
    }
}

void Model::setBlendFrames(int frames)
{
    blendFrames = frames;
}

void setModelBank(Model *model, int bank)
{
    if (model->externalBank) {
        model->animation = 0;
        model->externalBank = 0;
    }
    model->blendEnabled = 0;
    model->blending = 0;
    model->setBlendFrames(0);
    if (modelResources[bank].animations == model->animation)
        return;
    if (!modelFiles[bank].motion)
        return;
    model->bankId = bank;
    model->animation = modelResources[bank].animations;
}

void blendModelBank(Model *model, unsigned char *bank, int frames)
{
    if (model->externalBank) {
        model->animation = 0;
        model->externalBank = 0;
    }
    if (!frames) {
        model->blendEnabled = 0;
        model->blending = 0;
        model->setBlendFrames(0);
    } else {
        model->setBlendFrames(frames);
        model->blendEnabled = 1;
    }
    model->previousBank = model->animation;
    if (bank == model->animation)
        return;

    int i;
    for (i = 0; i < ModelResourceCount; ++i) {
        if (modelResources[i].animations == bank) {
            model->animation = modelResources[i].animations;
            model->bankId = i;
            break;
        }
    }
}
