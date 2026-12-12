#pragma once

#include "game_math.h"

// Character-specific and shared HCM files. Each section immediately
// follows the previous one, starting with the four-byte sequence list.
struct ShotHeader {
    unsigned char kind, sequenceCount;
    short phaseCount, shotCount, pathCount, orbitCount, unknown0a;
};

struct ShotSequence {
    unsigned char phaseCount, unknown01;
    short firstPhase;
};

struct ShotPhase {
    short endFrame;
    unsigned char shotCount, unknown03;
    short unknown04, firstShot;
};

struct ShotOffset {
    short x, y, z, unknown06;
};

struct CameraShot {
    unsigned char weight, motion, anchor, flags;
    ShotOffset eye, target;
    float fieldOfView;
    short motionIndex, unknown1a;
};

struct CameraPath {
    short duration;
    unsigned char motion, unknown03;
    ShotOffset eye, target;
    float rate;
};

struct CameraOrbit {
    short duration;
    unsigned char mode, unknown03;
    float distance, pitch, yaw;
};

struct ShotBank {
    void *buffer;
    ShotHeader *header;
    ShotSequence *sequences;
    ShotPhase *phases;
    CameraShot *shots;
    CameraPath *paths;
    CameraOrbit *orbits;
};

// Stage event files use a distinct format with 16-byte aligned keys.
struct EventCameraHeader {
    short sequenceCount, keyCount;
};

struct EventCameraSequence {
    unsigned char id, keyCount, firstKey, unknown03;
};

enum EventMotion { LinearMotion = 1, FilteredMotion = 2, ScaledMotion = 3 };

struct EventCameraKey {
    unsigned char unknown00, motion;
    short unknown02;
    short duration, moveFrames;
    float rate, fieldOfView;
    Vec4 eye, target, endEye, endTarget;
};

struct EventCameraBank {
    void *buffer;
    EventCameraHeader *header;
    EventCameraSequence *sequences;
    EventCameraKey *keys;
};

extern ShotBank shotBanks[3];
extern EventCameraBank eventCameraBank;

void clearShotBanks();
void parseShotBanks();
void releaseShotBanks();
void clearEventCameras();
void parseEventCameras();
void releaseEventCameras();
void clearCameraData();
void releaseCameraData();
int loadCameraData();

// The W components hold field of view, heading, eye distance and motion rate.
// Each rail has a second eye and target for interpolating the camera pose.
struct CameraRegion {
    Vec4 min, max;
    Vec4 eye, target;
    Vec4 endEye, endTarget;
    unsigned char motion;
};

struct CameraZone {
    CameraRegion *regions;
    unsigned char count;
};

struct StageCameras {
    CameraZone *zones;
    int count;
};

extern StageCameras stageCameras[31];
extern unsigned short cameraZone;
