#pragma once

#include "game_math.h"

struct ViewState {
    Vec4 up;
    Vec4 forward;
    Vec4 eye;
    Matrix4 view;
    Matrix4 viewProjection;
    Matrix4 unknownB0;
    Vec4 target;
};

struct ProjectionSettings {
    float focalLength;
    float scaleX, scaleY;
    float centerX, centerY;
    float minDepth, maxDepth;
    float nearPlane, farPlane;
    Matrix4 screenProjection;
    Matrix4 unknown64;
};

struct Camera {
    Vec4 eye;
    Vec4 angles;
    Vec4 forward;
    Vec4 up;
    Vec4 target;
    float focalLength;
    int farDepth;
    float farDistance;
    float farMargin;
    int unknown60;
    int nearDepth;
    float nearDistance;
    float nearMargin;
    Matrix4 unknown70;
    Matrix4 inverseViewProjection;
    Matrix4 wideViewProjection;
    Matrix4 clipViewProjection;
    Matrix4 clipToScreen;
};

extern Matrix4 identity;
extern ViewState *activeView;
extern ViewState primaryView, secondaryView;
extern ProjectionSettings viewports[3];
extern Camera cameras[4];
extern Camera *primaryCamera, *secondaryCamera;
void effectCameraPosition(int screen, Vec4 *out);

void initCameras();
void updatePrimaryView(Camera *camera);
void updateSecondaryView(Camera *camera);
void updateCameraDepth(Camera *camera);
void aimCamera(Camera *camera);
void setCameraBasis(Camera *camera, const Vec4 *up);
void matrixAngles(Vec4 *angles, const Matrix4 *basis);

void makeScreenProjection(Matrix4 *out, float focalLength, float scaleX, float scaleY,
                          float centerX, float centerY, float minDepth, float maxDepth,
                          float nearPlane, float farPlane);
void makeClipProjection(Matrix4 *clip, Matrix4 *screen, float focalLength,
                        float scaleX, float scaleY, float centerX, float centerY,
                        float minDepth, float maxDepth, float nearPlane, float farPlane,
                        float width, float height);
