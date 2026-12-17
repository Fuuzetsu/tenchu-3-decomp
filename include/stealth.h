#pragma once

#include "stage.h"

enum StealthAttack {
    NoStealthAttack, FromBehind, FromLeft, FromRight, FromFront, FromAbove, AcrossStep
};

struct StealthEffect : Task {
    Actor *attacker, *victim;
    int blend, action;
    short phase, gauge, delay, healed;
    float initialHealth;
};

int stealthModelClass(Actor *actor);
int classifyStealthAttack(Actor *target, Actor *attacker);
int checkAerialAttack(Actor *target, Actor *attacker);
Actor *tryStealthAttack(Actor *actor, Actor **targets, int count);
int prepareStealthVictim(Actor *victim, int action, Actor *attacker);
void healAttacker(Actor *attacker, float amount);
void destroyOnStageEnd(void *task);
void updateStealthEffect(void *task);
void unpairActors(Actor *actor);
void pairActors(Actor *attacker, Actor *victim);
void addStealthGauge(short amount, short player);

void skipStealthAttack(Actor *actor);
void finishSkippedStealth(Actor *actor);
void tesshuAirStealth(Actor *actor);
extern ActorFrameEvent tesshuAirEvents[];
void stepGroundStealth(Actor *actor);
void stepAirStealth(Actor *actor);

struct StealthNeedle : Task {
    ModelLighting model;
    Actor *actor;
    int action;
    short joint, phase;
    int unknown1c4;
};

void updateStealthNeedle(void *data);
StealthNeedle *createStealthNeedle(Actor *actor, short joint);

void rearStealth(Actor *actor);
void frontStealth(Actor *actor);
void leftStealth(Actor *actor);
void rightStealth(Actor *actor);
void airStealth(Actor *actor);
void ayameAirStealth(Actor *actor);
void acrossStepStealth(Actor *actor);

void stepStealthVictim(Actor *actor);
void frontStealthVictim(Actor *actor);
void rearStealthVictim(Actor *actor);
void leftStealthVictim(Actor *actor);
void rightStealthVictim(Actor *actor);
void airStealthVictim(Actor *actor);
void acrossStepVictim(Actor *actor);

struct HeartEffect : Task {
    ModelLighting model;
    Actor *actor;
    int action;
    short joint, beatDelay;
    float remaining;
    short phase, beat;
    float unknown1cc, unknown1d0;
    short cutDelay, unknown1d6;
};

void updateHeart(void *data);
void redrawHeart(void *data);
