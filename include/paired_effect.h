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
