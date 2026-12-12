#include "camera_control.h"
#include "linkage.h"
#include "screen.h"

enum ShakeType {
    NoShake = -1,
    ShakeVertical,
    ShakeHorizontal,
    PushDown,
    PushUp,
    PulseZoom
};

struct ShakePreset {
    unsigned char amplitude, cycles;
    unsigned short unknown02;
    float range;
};

struct PushPreset {
    unsigned char amplitude, rise, decay, percent;
    float range;
};

struct ZoomPreset {
    float amplitude;
    unsigned char rise, decay, risePercent, decayPercent;
};

DATA_SECTION ShakePreset shakePresets[] = {
    {2, 2, 0, 2000}, {3, 3, 0, 2000}, {6, 1, 0, 2000}, {1, 1, 0, 2000}, {5, 2, 0, 2000},
};

DATA_SECTION PushPreset pushPresets[] = {
    {6, 4, 9, 50, 2000}, {10, 4, 9, 50, 2000}, {16, 4, 9, 50, 2000},
    {1, 1, 1, 50, 2000}, {12, 4, 16, 50, 2000},
};

DATA_SECTION ZoomPreset zoomPresets[] = {
    {100, 3, 2, 70, 70}, {200, 3, 2, 70, 70}, {300, 3, 2, 70, 70},
    {10, 1, 1, 50, 50}, {10, 1, 1, 50, 50},
};

void resetCameraShake(int player)
{
    CameraController *playCam;
    int slot;
    ProjectionSettings *screen;
    if (player == -1) {
        for (slot = 0; slot < 2; ++slot) {
            playCam = cameraControllers[slot];
            if (playCam) {
                playCam->shakeType = NoShake;
                playCam->shakeIndex = -1;
                playCam->shakeCounter = 0;
                playCam->shakeFrame = 1;
                playCam->shakePhase = 0;
                screen = playCam->viewport;
                screen->centerY = 2048.0f;
                if (!(gameFlags & SplitScreen))
                    screen->centerX = 2048.0f;
                else if (slot == 0)
                    screen->centerX = 1888.0f;
                else
                    screen->centerX = 2208.0f;
            }
        }
    } else {
        playCam = cameraControllers[player];
        playCam->shakeType = NoShake;
        playCam->shakeIndex = -1;
        playCam->shakeCounter = 0;
        playCam->shakeFrame = 1;
        playCam->shakePhase = 0;
        screen = playCam->viewport;
        screen->centerY = 2048.0f;
        if (!(gameFlags & SplitScreen))
            screen->centerX = 2048.0f;
        else if (player == 0)
            screen->centerX = 1888.0f;
        else
            screen->centerX = 2208.0f;
    }
}

void shakeCamera(int player, int index, int type, const Vec4 *source)
{
    CameraController *playCam;
    int slot;
    if (player == -1) {
        for (slot = 0; slot < 2; ++slot) {
            playCam = cameraControllers[slot];
            if (playCam)
                startCameraShake(playCam, index, type, source);
        }
    } else {
        playCam = cameraControllers[player];
        startCameraShake(playCam, index, type, source);
    }
}

void startCameraShake(CameraController *control, int index, int type, const Vec4 *source)
{
    float strength, cutoff;
    Camera *view;
    float gap;
    if (source && type != PulseZoom) {
        view = control->camera;
        gap = distanceXYZ(&view->eye, source);
        gap -= 1000.0f;
        if (gap < 0.0f) {
            strength = 1.0f;
        } else {
            if (type <= ShakeHorizontal)
                cutoff = shakePresets[index].range;
            else
                cutoff = pushPresets[index].range;
            if (cutoff != 0.0f) {
                cutoff -= 1000.0f;
                if (gap > cutoff)
                    return;
                strength = 1.0f - (1.0f / cutoff) * gap;
            } else {
                strength = 1.0f;
            }
        }
    } else {
        strength = 1.0f;
    }
    control->shakeScale = strength;
    control->shakeType = (signed char)type;
    control->shakeIndex = (signed char)index;
    control->shakeCounter = 0;
    control->shakeFrame = 1;
    control->shakePhase = 0;
    control->shakeAmount = 0.0f;
}

void applyCameraShake(CameraController *control)
{
    float level;
    ProjectionSettings *settings;
    if (control->shakeType == NoShake)
        return;
    settings = control->viewport;
    settings->centerY = 2048.0f;
    if (!(gameFlags & SplitScreen))
        settings->centerX = 2048.0f;
    else if (control->player == 0)
        settings->centerX = 1888.0f;
    else
        settings->centerX = 2208.0f;

    switch (control->shakeType) {
    case ShakeVertical:
    case ShakeHorizontal:
        if (control->shakeFrame > shakePresets[control->shakeIndex].amplitude) {
            control->shakeType = NoShake;
            break;
        }
        // The division is integral and each cycle spends two frames
        // below the center coordinate and three above it.
        level = (shakePresets[control->shakeIndex].amplitude / control->shakeFrame) * control->shakeScale;
        if (control->shakeType == ShakeVertical) {
            if (control->shakeCounter < 2)
                settings->centerY -= level;
            else
                settings->centerY += level;
        } else {
            if (control->shakeCounter < 2)
                settings->centerX -= level;
            else
                settings->centerX += level;
        }
        ++control->shakeCounter;
        if (control->shakeCounter > 4) {
            control->shakeCounter = 0;
            ++control->shakePhase;
            if (control->shakePhase > shakePresets[control->shakeIndex].cycles - 1) {
                control->shakePhase = 0;
                ++control->shakeFrame;
            }
        }
        break;
    case PushDown:
    case PushUp:
        if (control->shakeFrame > pushPresets[control->shakeIndex].rise + pushPresets[control->shakeIndex].decay) {
            control->shakeType = NoShake;
            break;
        }
        if (control->shakeFrame < pushPresets[control->shakeIndex].rise) {
            control->shakeAmount += (pushPresets[control->shakeIndex].amplitude - control->shakeAmount)
                                  * (pushPresets[control->shakeIndex].percent * 0.01f);
        } else {
            control->shakeAmount -= (pushPresets[control->shakeIndex].percent * 0.01f) * control->shakeAmount;
        }
        if (control->shakeType == PushDown)
            settings->centerY += control->shakeScale * control->shakeAmount;
        else
            settings->centerY -= control->shakeScale * control->shakeAmount;
        ++control->shakeFrame;
        break;
    case PulseZoom:
        if (control->shakeFrame > zoomPresets[control->shakeIndex].rise + zoomPresets[control->shakeIndex].decay) {
            control->shakeType = NoShake;
            break;
        }
        if (control->shakeFrame < zoomPresets[control->shakeIndex].rise + 1) {
            if (!zoomPresets[control->shakeIndex].risePercent) {
                control->shakeAmount += zoomPresets[control->shakeIndex].amplitude / zoomPresets[control->shakeIndex].rise;
            } else {
                control->shakeAmount += (zoomPresets[control->shakeIndex].amplitude - control->shakeAmount)
                                      * (zoomPresets[control->shakeIndex].risePercent * 0.01f);
            }
        } else {
            control->shakeAmount -= (zoomPresets[control->shakeIndex].decayPercent * 0.01f) * control->shakeAmount;
        }
        control->camera->focalLength += control->shakeAmount;
        ++control->shakeFrame;
        break;
    }
}
