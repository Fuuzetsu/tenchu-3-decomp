#pragma once

#include "stage.h"

struct FireBreath {
    ModelLighting *model;
    Vec4 origin, position[60], velocity[60];
    float angle[60], spin[60], size[60];
    short tile[60];
    unsigned char alpha[60];
    short timer[60], life, phase[60], slot;
};

struct FireBreathManager : Task {
    FireBreath breath[5];
    short active[5];
};

extern FireBreathManager *fireBreaths;
void startFireBreathManager();
void updateFireBreaths(void *data);
void drawFireBreaths(void *data);
FireBreath *createFireBreath(ModelLighting *model, int duration);
void stopFireBreath(FireBreath *flame);
void stepFireBreath(FireBreath *flame);
void drawFireBreath(FireBreath *flame);
void renderFireBreath(FireBreath *flame);

struct AttackBody : CollisionBody {
    Vec4 direction;
    Actor *owner;
};

struct FirePulse : AttackBody {
    unsigned char unknownB4[4];
    short hit, unknownBA;
    float speed, distance;
    unsigned unknownC4;
    short phase;
};

void initAttackBody(AttackBody *body, Actor *owner, float damage, float radius,
                    float height, unsigned flags, signed char shape);
void cancelFireBreath(Actor *actor);
void fireBreathAction(Actor *actor);
void emitFirePulse(Actor *actor);
void updateFirePulse(void *data);
