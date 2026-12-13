#pragma once

#include "scene_actor.h"

struct KaguraWolfEffect : Task {
    JointScene *scene;
    int frame;
    Vec4 position[56];
    unsigned char life[56], tile[56];
    int glowTime;
    Vec4 glow;
    float angle, secondAngle;
    unsigned char fading;
    union {
        unsigned color;
        struct {
            unsigned char red : 8;
            unsigned char green : 8;
            unsigned char blue : 8;
            unsigned char alpha : 8;
        };
    };
};

void createKaguraWolfEffect(JointScene *scene, int option);
void updateKaguraWolfEffect(void *data);
void drawKaguraWolfEffect(void *data);
void renderKaguraMist(KaguraWolfEffect *effect);

struct PlayerJointEffect : Task {
    JointScene *scene;
    int frame, scroll;
    float x[100], y[100], vx[100], vy[100], angle[100], spin[100];
    short tile[100];
    float size[100];
    unsigned char alpha[100];
    short life[100], phase[100];
};

void createPlayerJointEffect(JointScene *scene, int option);
void updatePlayerJointEffect(void *data);
void drawPlayerJointEffect(void *data);
void renderJointOverlay(PlayerJointEffect *mist);

extern PlayerJointEffect jointPlaybackMist;
void resetJointPlaybackMist();
void updateJointPlaybackMist();
