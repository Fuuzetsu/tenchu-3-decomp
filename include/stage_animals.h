#pragma once

#include "stage.h"

enum AnimalKind { StageCat, StageFrog, StageRodent, StageBeetle };

enum AnimalCommand {
    PlaceAnimal, RotateAnimal, PauseAnimal, WalkAnimal, MoveAnimal, AwaitPlayer, RepeatRoute
};

enum AnimalMotion {
    FollowGround = 10, HopToPoint = 20, FollowLine = 30, RestAnimal = 50,
    WaitForApproach = 100, NextAnimalCommand = 200
};

struct AnimalStep {
    int command, a, b, c;
};

struct AnimalSpawn {
    unsigned short variant, reserved;
    AnimalStep *route;
};

struct AnimalModel {
    unsigned char model, kind;
};

struct StageAnimal : CollisionBody {
    ModelLighting lighting;
    Vec4 location, previous, velocity, target;
    unsigned short unknown278, kind;
    short phase, motion, hopPhase, timer, unknown284, wait;
    int player;
    float speed, distanceSquared, unknown294;
    float distance[2], floorOffset;
    AnimalSpawn *spawn;
    AnimalStep *step;
    unsigned playerStates[2], nearestState;
};

extern AnimalModel animalModels[6];
extern int *animalClips[4];
extern AnimalSpawn stage0Frogs[], stage0Rodents[], stage3Animals[], stage5Animals[], stage26Animals[], stage28Animals[];

float sampleAnimalPlayers(StageAnimal *animal);
int turnAnimal(StageAnimal *animal, const Vec4 *target, float rate, float tolerance);
void moveAnimalToward(StageAnimal *animal, const Vec4 *target, float speed);
void moveAnimalForward(StageAnimal *animal, float speed);
int animalInRange(StageAnimal *animal, const Vec4 *target, float radius);
void playAnimalClip(StageAnimal *animal, int clip, int hold);
void advanceAnimalClip(StageAnimal *animal);
int followAnimalLine(StageAnimal *animal, const Vec4 *target, float speed);
int walkAnimalTo(StageAnimal *animal, const Vec4 *target, float rate, float speed);
int hopFrogTo(StageAnimal *animal, const Vec4 *target);
void readAnimalStep(StageAnimal *animal);
void followAnimalRoute(StageAnimal *animal);
void startStageAnimals(int stage);
void loadStageAnimal(void *task);
void updateRodent(void *task);
void updateCat(void *task);
void updateFrog(void *task);
void updateBeetle(void *task);
void drawStageAnimal(void *task);
void releaseStageAnimal(void *task);
