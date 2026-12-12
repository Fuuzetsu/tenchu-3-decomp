#include "view.h"

void makeScreenProjection(Matrix4 *out, float focalLength, float scaleX, float scaleY,
                          float centerX, float centerY, float minDepth, float maxDepth,
                          float nearPlane, float farPlane)
{
    float zBase = (-maxDepth * nearPlane + minDepth * farPlane) / (-nearPlane + farPlane);
    float depthMultiplier = farPlane * nearPlane * (-minDepth + maxDepth) / (-nearPlane + farPlane);
    Matrix4 viewport;

    copyMatrix(out, &identity);
    out->rows[0].x = focalLength;
    out->rows[1].y = focalLength;
    out->rows[2].z = 0.0f;
    out->rows[3].w = 0.0f;
    out->rows[3].z = 1.0f;
    out->rows[2].w = 1.0f;

    copyMatrix(&viewport, &identity);
    viewport.rows[0].x = scaleX;
    viewport.rows[1].y = scaleY;
    viewport.rows[2].z = depthMultiplier;
    viewport.rows[3].x = centerX;
    viewport.rows[3].y = centerY;
    viewport.rows[3].z = zBase;
    multiplyMatrices(out, &viewport, out);
}

void makeClipProjection(Matrix4 *clip, Matrix4 *screen, float focalLength,
                        float scaleX, float scaleY, float centerX, float centerY,
                        float minDepth, float maxDepth, float nearPlane, float farPlane,
                        float width, float height)
{
    float xmax = width / 2.0f * nearPlane / focalLength;
    float ymax = height / 2.0f * nearPlane / focalLength;
    float zBase = (-maxDepth * nearPlane + minDepth * farPlane) / (-nearPlane + farPlane);
    float depthMultiplier = farPlane * nearPlane * (-minDepth + maxDepth) / (-nearPlane + farPlane);
    Matrix4 lens, viewport;

    // The intermediate screen projection stays local to this function.
    copyMatrix(&lens, &identity);
    lens.rows[0].x = focalLength;
    lens.rows[1].y = focalLength;
    lens.rows[2].z = 0.0f;
    lens.rows[3].w = 0.0f;
    lens.rows[3].z = 1.0f;
    lens.rows[2].w = 1.0f;
    copyMatrix(&viewport, &identity);
    viewport.rows[0].x = scaleX;
    viewport.rows[1].y = scaleY;
    viewport.rows[2].z = depthMultiplier;
    viewport.rows[3].x = centerX;
    viewport.rows[3].y = centerY;
    viewport.rows[3].z = zBase;
    multiplyMatrices(&lens, &viewport, &lens);

    copyMatrix(clip, &identity);
    clip->rows[0].x = 2.0f * nearPlane / (xmax - -xmax);
    clip->rows[1].y = 2.0f * nearPlane / (ymax - -ymax);
    clip->rows[2].z = (farPlane + nearPlane) / (farPlane - nearPlane);
    clip->rows[3].z = farPlane * nearPlane * -2.0f / (farPlane - nearPlane);
    clip->rows[2].w = 1.0f;
    clip->rows[3].w = 0.0f;

    copyMatrix(screen, &identity);
    screen->rows[0].x = focalLength * scaleX * xmax / nearPlane;
    screen->rows[1].y = focalLength * scaleY * ymax / nearPlane;
    screen->rows[2].z = (-maxDepth + minDepth) / 2.0f;
    screen->rows[3].z = (maxDepth + minDepth) / 2.0f;
    screen->rows[3].x = centerX;
    screen->rows[3].y = centerY;
    screen->rows[3].w = 1.0f;
}
