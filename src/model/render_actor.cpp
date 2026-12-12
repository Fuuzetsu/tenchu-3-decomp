#include "controller.h"
#include "model_channel.h"
#include "model_frame.h"
#include "model_motion.h"
#include "model_pool.h"
#include "screen.h"
#include "stage.h"
#include "wind.h"

void Model::setBlendMode(signed char mode)
{
    blendMode = mode;
}

void ModelAttachment::addWind(const ApiVector3 &wind)
{
    movement += wind;
}

void renderActorModel(ModelLighting *model, int mode)
{
    int i;
    Model *instance = model->instance;
    int start = 0;
    int active = 0;
    unsigned renderFlags;
    if (model->resource != modelResources[model->modelId].model)
        return;
    if (mode) {
        Vec4 light;
        setBoundsTransform(&model->transform);
        scaleXYZ(&light, &model->lightScale, 1.0f / 128.0f);
        multiplyVector(&light, &ambientColors[model->ambientIndex], &light);
        interpolateVector(&model->ambient, &model->ambient, &light, 0.2f);
    }
    {
        int passes = 1;
        for (int pass = 0; pass < passes; ++pass) {
            if (model->flags & 0x18000) {
                if (model->flags & 0x10000)
                    instance->setBlendMode(1);
                else
                    instance->setBlendMode(2);
            } else {
                instance->setBlendMode(0);
            }
            renderFlags = model->renderFlags;
            if ((model->viewDetail[modelView] & 3) <= 1 && !(model->flags & 16)) {
                for (i = 0; i < 4; ++i) {
                    if (renderFlags & 1) {
                        ModelChannel *channel = model->channels[i];
                        if (channel) {
                            if (!(gameFlags & GamePaused))
                                updateModelChannel(channel);
                            applyModelChannel(channel, model);
                        }
                    }
                    renderFlags >>= 1;
                }
            }

            if (isSessionHost()) {
                instance->outsideHostView = 0;
                if (boundsOutsideView(
                        ApiVector3(model->worldMin.x - 200.0f, -model->worldMax.y - 200.0f, model->worldMin.z - 200.0f),
                        ApiVector3(model->worldMax.x + 200.0f, -model->worldMin.y + 200.0f, model->worldMax.z + 200.0f)))
                    instance->outsideHostView = 1;
            }
            if (currentStage != 26) {
                if (boundsOutsideView(
                        ApiVector3(model->worldMin.x, -model->worldMax.y, model->worldMin.z),
                        ApiVector3(model->worldMax.x, -model->worldMin.y + 20.0f, model->worldMax.z)))
                    return;
            }
            if (instance->attachmentCount) {
                Vec4 wind;
                sampleClothWind(&model->origin, &wind);
                for (i = 0; i < instance->attachmentCount; ++i)
                    instance->attachments[i]->addWind(ApiVector3(wind.x, wind.y, wind.z));
                if (!(gameFlags & GamePaused))
                    instance->updateAttachments();
            }
            if (model->renderFlags & 0x1000)
                instance->setMaterialOption("Option", 1);
            else
                instance->setMaterialOption("Option", 0);
            drawActorMesh(model, 0, 0);
        }
    }
}
