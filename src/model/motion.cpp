#include "model_motion.h"

void initLegacyMotion(ModelLighting *model, int bank, unsigned offset)
{
    if (!offset && !modelResources[bank].animations) {
        model->motionFlags |= NoMotion;
        advanceModelAnimation(model);
        return;
    }
    unsigned char *base = animationBank(bank);
    model->motionFlags &= ~(NoMotion | ReachedLastFrame);
    model->motionFrameBits = 0;
    model->frame = -1;
    model->motion = base + offset;
    model->motionData = model->motion + sizeof(MotionHeader);
    model->lastFrame = (float)((((MotionHeader *)model->motion)->frames - 1) & 0x7ffe);
    stepModelMotion(model, 1);
}

// The retail guard accepts index == count + 2. Keep that upper-bound quirk.
void initBankMotion(ModelLighting *model, int id, unsigned index)
{
    Model *mesh = model->instance;
    unsigned *bank = (unsigned *)modelResources[id].animations;
    if (!modelResources[id].animations) {
        model->motionFlags |= NoMotion;
        advanceModelAnimation(model);
        return;
    }
    if (index > bank[1] + 2) {
        model->motionFlags |= NoMotion;
        advanceModelAnimation(model);
        return;
    }
    if (index < 2) {
        model->motionFlags |= NoMotion;
        advanceModelAnimation(model);
        return;
    }

    unsigned char *bankData = animationBank(id);
    // A bank motion becomes an address here. External motions and blends
    // leave the offset in the model and bind the bank on the instance.
    unsigned long command = ((unsigned *)bankData)[index];
    command += (unsigned long)bankData;
    model->motionFlags &= ~(NoMotion | ReachedLastFrame);
    model->motionFrameBits = 0;
    model->frame = -1;
    model->motion = (unsigned char *)command;
    model->motionData = model->motion + sizeof(MotionHeader);
    setModelBank(mesh, id);
    mesh->selectMotion(index);
    mesh->newMotion = 1;
    stepModelMotion(model, 1);
}

void initExternalMotion(ModelLighting *model, unsigned char *bank, unsigned index)
{
    Model *mesh = model->instance;
    if (index > ((unsigned *)bank)[1] + 2) {
        model->motionFlags |= NoMotion;
        advanceModelAnimation(model);
        return;
    }
    if (index < 2) {
        model->motionFlags |= NoMotion;
        advanceModelAnimation(model);
        return;
    }

    unsigned char *bankData = bank;
    unsigned command = ((unsigned *)bankData)[index];
    model->motionFlags &= ~(NoMotion | ReachedLastFrame);
    model->motionFrameBits = 0;
    model->frame = -1;
    model->motion = (unsigned char *)(unsigned long)command;
    model->motionData = model->motion + sizeof(MotionHeader);
    mesh->animation = bankData + command;
    mesh->externalBank = 1;
    mesh->selectMotion(index);
    stepModelMotion(model, 1);
}

void initModelAnimation(ModelLighting *model, int bank, int offset)
{
    if (model->format == OldModel)
        initLegacyMotion(model, bank, offset);
    else if (model->format == NewModel)
        initBankMotion(model, bank, offset);
}

int advanceModelAnimation(ModelLighting *model)
{
    return stepModelMotion(model, 0);
}

int blendExternalMotion(ModelLighting *model, unsigned char *bank, unsigned index, int frames)
{
    Model *mesh = model->instance;
    if (index > ((unsigned *)bank)[1] + 2) {
        model->motionFlags |= NoMotion;
        return 0;
    }
    if (index < 2) {
        model->motionFlags |= NoMotion;
        return 0;
    }
    unsigned char *bankData = bank;
    unsigned command = ((unsigned *)bankData)[index];
    model->motion = (unsigned char *)(unsigned long)command;
    mesh->animation = bankData + command;
    mesh->externalBank = 1;
    mesh->selectMotion(index);
    return prepareModelBlend(model, frames);
}

int blendModelAnimation(ModelLighting *model, int bank, unsigned offset, int frames)
{
    Model *mesh = model->instance;
    unsigned index;
    if (offset < 2) {
        model->motionFlags |= NoMotion;
        return 0;
    }
    unsigned char *entries = animationBank(bank);
    if (!entries)
        return 0;
    if (model->format == OldModel) {
        model->motion = entries + offset;
        return prepareModelBlend(model, frames);
    } else if (model->format == NewModel) {
        unsigned *lookup = (unsigned *)entries;
        index = offset;
        unsigned char *block = modelResources[bank].animations;
        blendModelBank(mesh, entries, frames);
        mesh->selectMotion(offset);
        if (model->motionFlags & DisableTranslation)
            mesh->setJointTranslation(0, 1);
        else
            mesh->setJointTranslation(1, 1);
        model->motionFlags &= ~ReachedLastFrame;
        if (model->motionFlags & HoldFinalFrame)
            mesh->setLoop(0);
        else
            mesh->setLoop(1);
        offset = lookup[index];
        model->motion = (unsigned char *)(unsigned long)offset;
        return prepareModelBlend(model, frames);
    }
    return 0;
}

int prepareModelBlend(ModelLighting *lighting, int frames)
{
    Model *model = lighting->instance;
    lighting->motionFlags &= ~BlendComplete;
    lighting->motionData = lighting->motion + sizeof(MotionHeader);
    lighting->frame = 0;
    JointPose *joints = lighting->joints;
    unsigned char *coords = lighting->motionData;
    Vec4 base;
    zeroVector(&base);
    float step = 1.0f / frames;
    int index;
    for (index = 0; index < lighting->jointCount; ++index) {
        joints[index].step = step;
        joints[index].weightBits = 0;
        if (index == 4 || index == 6) {
            // These joints keep the default weight and step.
        } else {
            if (index == 2 || index == 3)
                continue;
            // The first argument sets the byte. The second selects the joint.
            // Keep this ordering even when the two indices differ.
            if (index == 0) {
                if (lighting->motionFlags & SkipRootBlend) {
                    joints[index].weight = 1.0f;
                    joints[index].stepBits = 0;
                    model->setJointBlend(0, 0);
                } else {
                    model->setJointBlend(0, 1);
                }
            }
            if (index == 1) {
                if (lighting->motionFlags & SkipJointOneBlend) {
                    joints[index].weight = 1.0f;
                    joints[index].stepBits = 0;
                    model->setJointBlend(1, 0);
                } else {
                    model->setJointBlend(1, 1);
                }
            }
        }
    }
    return 0;
}
