#pragma once

#include "view.h"
#include "collision.h"
#include "input.h"

enum CameraMode {
    FollowCamera = 0,
    SwayCamera = 9,
    TremorCamera = 16,
    VerticalCamera = 17,
    RebaseCamera = 48,
    ShotCamera = 49,
    EventCamera = 50
};

struct EventPlayback {
    unsigned char *finished;
    Vec4 *eye;
    short elapsed, frame;
    unsigned char sequence, key, keyIndex, skippable;
    int previousMode;
};

struct ShotPlayback {
    const Vec4 *first, *second;
    const float *firstHeading, *secondHeading;
    const Vec4 *alternate;
    unsigned char sequence, phase, shot, collision;
    short elapsed, frame;
};

struct CameraModeSettings {
    unsigned char pose, offset, track, transition;
    float poseStep, motionRate;
};

struct CameraPose {
    Vec4 eye, target;
};

struct CameraPresets {
    CameraModeSettings *modes;
    Vec4 *offsets;
    CameraPose *poses;
};

extern CameraPresets characterCameras[3];

struct CameraSway {
    short delay, increasing, step;
};

struct CameraTremor {
    short delay, elapsed;
    unsigned char frame, direction, interval, unknown07;
};

struct CameraController : CollisionBody {
    Vec4 eyeHistory[3], targetHistory[3];
    Vec4 eye, target;
    Vec4 baseOffset, offset;
    Vec4 localEye, localTarget;
    Vec4 eyeAngles, targetAngles;
    Matrix4 transform;
    int poseIndex;
    Vec4 subject, anchor;
    float heading, currentHeading;
    float pitchOffset, entryPitch;
    float previousHeading;
    Vec4 previousSubject;
    float clipRadius;
    int mode, previousMode, modeParam, viewType;
    short state;
    short turnFrames, unknown220;
    unsigned char clipDelay, stateOverride;
    float zoom;
    unsigned buttons, pressed;
    StickAxes sticks;
    short character, unknown236, tiltFrames, panFrames;
    short transitionFrame, modePhase, unknown240;
    unsigned char lookFrames, player;
    float regionHeading;
    signed char regionIndex;
    unsigned char regionChanged, blockedFrames, unknown24b;
    signed char shakeType, shakeIndex;
    unsigned char shakePhase, shakeCounter;
    short shakeFrame, unknown252;
    float shakeScale, shakeAmount;
    Camera *camera;
    ProjectionSettings *viewport;
    union {
        CameraSway sway;
        CameraTremor tremor;
        short verticalDelay;
        unsigned char motionData[0x20];
    };
    union {
        EventPlayback event;
        ShotPlayback shot;
        unsigned char modeData[0x20];
    };
    CameraPresets *presets;
};

extern CameraController *cameraControllers[2];
extern float cameraFocalLengths[2];

void clearCameraHistory(CameraController *control, Vec4 *history);
void filterEventMotion(CameraController *control, Vec4 *history, Vec4 *motion, float rate);
void filterShotMotion(CameraController *control, Vec4 *history, Vec4 *motion, float rate);
void filterCameraMotion(CameraController *control, Vec4 *history, Vec4 *motion, float rate);
void recordCameraMotion(CameraController *control, Vec4 *history, Vec4 *motion, float rate);

void startCameraEvent(int player, int id, unsigned char *finished, Vec4 *eye, unsigned char skippable);
void updateCameraEvent(CameraController *control);
void endCameraEvent(int player);
void updateCameraShot(CameraController *control);
void applyCameraShake(CameraController *control);
void changeCameraMode(int player, int mode, int param, const Vec4 *subject,
                      float heading, int unused, int reset);

void setCameraFocalLength(CameraController *control, int index);
void setCameraHeading(CameraController *control, float heading);
void snapCameraHeading(CameraController *control);
float followCameraHeading(CameraController *control, float rate);
void setCameraTransition(CameraController *control, int transition);
int cameraState(int player);
void overrideCameraState(int player, unsigned char state);

void setShotAnchors(CameraController *control, const Vec4 *first, const Vec4 *second,
                    const float *firstHeading, const float *secondHeading, const Vec4 *alternate);
void startCameraShot(int player, int id, int unused,
                     const Vec4 *first, const Vec4 *second, const float *firstHeading,
                     const float *secondHeading, const Vec4 *alternate);
void disableShotCollision(int player);
void selectShotAnchor(CameraController *control, unsigned char mode);
float orbitAngles(Vec4 *angles, const Vec4 *eye, const Vec4 *target);
void positionCameraShot(CameraController *control, const Vec4 *anchor, float heading,
                        Vec4 *eye, Vec4 *target, const Vec4 *localEye, const Vec4 *localTarget,
                        const Vec4 *angles);

void resetCameraShake(int player);
void shakeCamera(int player, int index, int type, const Vec4 *source);
void startCameraShake(CameraController *control, int index, int type, const Vec4 *source);

int clipCameraLine(CameraController *control, const Vec4 *target, const Vec4 *eye, Vec4 *out, Vec4 *normal);
int clipCameraRadius(CameraController *control, const Vec4 *eye, float radius, Vec4 *out);
int clipCameraShot(CameraController *control, const Vec4 *target, const Vec4 *eye,
                   Vec4 *out, Vec4 *normal, int enabled);
void resetCameraController(CameraController *control, const Vec4 *position, float heading, int mode);
void updateCameraSequence(void *task);
void createCameraController(int player, const Vec4 *position, float heading, int character);
void selectCameraOffset(CameraController *control, int mode);
void transformCameraPose(CameraController *control, float heading, Vec4 *eye, Vec4 *target,
                         Vec4 *localEye, Vec4 *localTarget);

void clearViewBoxes();
int buildViewBoxes(float distance, int count);
int viewBoxIndex(int player, const Vec4 *point);

void shakePlayerView(int player);
int cameraRegionChanged(int player);
int updateSpecialCamera(CameraController *control);
void updateRegionCamera(CameraController *control, Vec4 *subject, float heading, int reset);

enum { RegionView = 4 };
void updatePlayerCamera(int player, Vec4 *subject, float heading, int viewType);
void selectCameraPose(CameraController *control, int index);
void selectModePose(CameraController *control, int mode);
void updateSwayCamera(CameraController *control, const Vec4 *subject, float heading);
void updateTremorCamera(CameraController *control, const Vec4 *subject, float heading);
void updateVerticalCamera(CameraController *control, const Vec4 *subject, float heading);
int updateFollowCamera(CameraController *control);

void orbitCameraPose(CameraController *control, Vec4 *eye, Vec4 *target,
                     const Vec4 *localEye, const Vec4 *localTarget);
void orientCameraPose(CameraController *control, Vec4 *eye, Vec4 *target,
                      Vec4 *localEye, Vec4 *localTarget);
void pitchCameraEye(Vec4 *eye, const Vec4 *target, float pitch);
float pitchForTerrain(CameraController *control, Vec4 *eye, const Vec4 *target, int profile);
int clipFollowCamera(CameraController *control, Vec4 *eye, Vec4 *target,
                     const Vec4 *inputEye, const Vec4 *inputTarget);
