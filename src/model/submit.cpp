#include "fade.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "projection.h"
#include "screen.h"
#include "view.h"

DATA_SECTION Matrix4 modelProjection[2] = {};
DATA_SECTION Matrix4 boundsTransform = {};
DATA_SECTION unsigned boundsColors[8][2] = {
    {0x20101010, 0xff101010}, {0x20000080, 0xff0000ff},
    {0x20008000, 0xff00ff00}, {0x20008080, 0xff00ffff},
    {0x20800000, 0xffff0000}, {0x20800080, 0xffff00ff},
    {0x20808000, 0xffffff00}, {0x20808080, 0xffffffff}
};
DATA_SECTION unsigned short drawPriorities[104] = {
    74, 72, 73, 68, 68, 76, 67, 75, 77, 77,
    66, 66, 69, 70, 71, 62, 62, 63, 61, 64,
    60, 65, 59, 58, 57, 56, 55, 54, 53, 52,
    51, 50, 37, 37, 37, 38, 39, 42, 40, 40,
    41, 5, 6, 7, 78, 8, 9, 10, 11, 12,
    13, 43, 43, 14, 15, 16, 17, 18, 19, 20,
    21, 22, 23, 7, 48, 47, 49, 46, 45, 24,
    25, 26, 44, 27, 28, 29, 30, 31, 32, 33,
    34, 35, 36, 36, 84, 85, 86, 87, 88, 89,
    90, 91, 92, 93, 94, 0, 1, 2, 3, 4,
    4, 0, 0, 0
};

void drawDebugBounds(const Vec4 *start, const Vec4 *end, unsigned color, int mode);

void saveModelProjection()
{
    if (!(gameFlags & GamePaused)) {
        copyMatrix(&modelProjection[0], &primaryView.viewProjection);
        copyMatrix(&modelProjection[1], &secondaryView.viewProjection);
    }
    activeView = &primaryView;
}

void setBoundsTransform(const Matrix4 *transform)
{
    boundsTransform.rows[0].x = transform->rows[0].x;
    boundsTransform.rows[0].y = transform->rows[0].y;
    boundsTransform.rows[0].z = transform->rows[0].z;
    boundsTransform.rows[0].w = transform->rows[0].w;
    boundsTransform.rows[1].x = transform->rows[1].x;
    boundsTransform.rows[1].y = transform->rows[1].y;
    boundsTransform.rows[1].z = transform->rows[1].z;
    boundsTransform.rows[1].w = transform->rows[1].w;
    boundsTransform.rows[2].x = transform->rows[2].x;
    boundsTransform.rows[2].y = transform->rows[2].y;
    boundsTransform.rows[2].z = transform->rows[2].z;
    boundsTransform.rows[2].w = transform->rows[2].w;
    boundsTransform.rows[3].x = transform->rows[3].x;
    boundsTransform.rows[3].y = transform->rows[3].y;
    boundsTransform.rows[3].z = transform->rows[3].z;
    boundsTransform.rows[3].w = transform->rows[3].w;
}

void transformBound(Vec4 *out, const Vec4 *in)
{
    ApiVector4 point;
    point.x = in->x;
    point.y = in->y;
    point.z = in->z;
    point.w = in->w;
    apiTransform4(&point, &point, &boundsTransform);
    out->x = point.x;
    out->y = point.y;
    out->z = point.z;
    out->w = point.w;
}

void updateModelBounds(ModelLighting *model)
{
    if (model->motionFlags & NoMotion) {
        setBoundsTransform(&model->transform);
        transformBound(&model->worldMin, &model->localMin);
        transformBound(&model->worldMax, &model->localMax);
    } else {
        addDisplacement(&model->worldMin, &model->position, &model->localMin);
        addDisplacement(&model->worldMax, &model->position, &model->localMax);
    }
}

int drawActorModel(ModelLighting *model, int mode)
{
    Vec4 position;
    int key;
    if (screenFadeAlpha == 128)
        return -1;
    if (model->resource != modelResources[model->modelId].model) {
        if (model->submittedFrame + 3 < renderFrame)
            setActorAppearance(model, model->modelId);
        model->flags |= 0x1000;
        return -1;
    }
    ++modelDrawRequests;
    model->requestedFrame = renderFrame;
    setProjection(&modelProjection[0]);
    transformVector(&position, &model->position);
    key = truncateFloat(position.z);
    if (mode & 0x800) {
        if (key < 0)
            key = 0;
        else if (key > 0x7fffff00)
            key = 0x7fffff00;
    }
    updateModelBounds(model);
    mode |= 0x4000;
    if (model->flags & 0x40000)
        mode |= 0x5000;
    if (model->flags & 0x3000) {
        model->flags &= ~0x1000;
        ++skippedModels;
        return -1;
    }
    int unused = 0;
    if (gameFlags & SplitScreen)
        model->flags |= 0x300;
    else
        model->flags |= 0x100;
    key >>= 8;
    model->drawMode = mode & 0xffff;
    model->sortKey = drawPriorities[model->modelId] * 4 + ((mode & 0x7000) << 16);
    queueModelNode(model);
    model->submittedFrame = renderFrame;
    return key;
}

int drawModel(ModelLighting *model, int mode)
{
    Vec4 position;
    int key;
    int showBounds = 1;
    if (screenFadeAlpha == 128)
        return -1;
    if (model->modelId == 94)
        mode = 0x1002;
    else if (model->format == NewModel)
        return drawActorModel(model, mode);
    ++modelDrawRequests;
    model->requestedFrame = renderFrame;
    setProjection(&modelProjection[0]);
    applyProjection(&position, &model->position);
    key = truncateFloat(position.z);
    if (mode & 0x800) {
        if (key < 0)
            key = 0;
        else if (key > 0x7fffff00)
            key = 0x7fffff00;
    }
    if (!(mode & 0x800)) {
        if (displayFlags & 32) {
            unsigned color = showBounds ? 0x40020202 : boundsColors[((unsigned long)model->base >> 4) & 7][0];
            if (model->flags & 0x4000)
                color = 0xffffff00;
            drawDebugBounds(&model->worldMin, &model->worldMax, color, 1);
        }
    } else {
        if (gameFlags & SplitScreen)
            model->flags |= 0x300;
        else
            model->flags |= 0x100;
    }
    key >>= 8;
    model->drawMode = mode & 0xffff;
    model->sortKey = model->modelId * 4 + ((mode & 0x7000) << 16);
    queueModelNode(model);
    model->submittedFrame = renderFrame;
    return key;
}

void setModelLights(ModelLighting *model, int first, int second, int third, int fourth, int ambient)
{
    model->nearest[0] = first;
    model->nearest[1] = second;
    model->nearest[2] = third;
    model->nearest[3] = fourth;
    if (model->ambientIndex != 8)
        model->ambientIndex = ambient;
}

void attachModel(ModelLighting *model, ModelLighting *parent, int joint, int mode)
{
    model->parent = parent;
    model->parentJoint = joint;
    model->attachmentMode = mode;
}

int releaseModelResource(int id)
{
    if (modelResources[id].model) {
        Model *resource = modelResources[id].model;
        resource->close();
        resource->closeMotion();
        releaseModel(resource);
    }
    modelResources[id].flags = 0;
    modelResources[id].model = 0;
    modelResources[id].lighting = 0;
    modelResources[id].animations = 0;
    return 1;
}
