#include "view.h"
#include "projection.h"

extern "C" float sqrtf(float value);

void updateCameraDepth(Camera *camera)
{
    Vec4 viewDirection, lengths, nearVector;
    ProjectedPoint nearPoint, farScreen;
    subtractPosition(&viewDirection, &camera->target, &camera->eye);
    squareVector(&lengths, &viewDirection);
    normalizedVector(&viewDirection, &viewDirection);

    // This path uses the primary projection even for the secondary camera.
    setProjection(&primaryView.viewProjection);
    if (camera->nearMargin > 0.0f) {
        float distance = sqrtf(lengths.x + lengths.y + lengths.z) - camera->nearMargin;
        if (distance < 0.0f)
            distance = 0.0f;
        camera->nearDistance = distance;
        scaleXYZ(&nearVector, &viewDirection, distance);
        addVectorInPlace(&nearVector, &camera->eye);
        nearVector.w = 1.0f;
        projectPoint(&nearPoint, &nearVector);
    } else {
        nearPoint.z = 0;
    }
    camera->nearDepth = nearPoint.z;

    if (camera->farMargin > 0.0f) {
        Vec4 farBound;
        float offset = sqrtf(lengths.x + lengths.y + lengths.z) + camera->farMargin;
        camera->farDistance = offset;
        scaleXYZ(&farBound, &viewDirection, offset);
        addVectorInPlace(&farBound, &camera->eye);
        farBound.w = 1.0f;
        projectPoint(&farScreen, &farBound);
    } else {
        farScreen.z = 0;
    }
    camera->farDepth = farScreen.z;

    if (camera->farDepth >= 0xfff000)
        camera->farDepth = 0xffefff;
    else if (camera->farDepth <= 0)
        camera->farDepth = 0;
    if (camera->nearDepth >= 0xfff000)
        camera->nearDepth = 0xffefff;
    else if (camera->nearDepth <= 0)
        camera->nearDepth = 0;
}
