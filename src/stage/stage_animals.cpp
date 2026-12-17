#include "stage_animals.h"
#include "actor_events.h"
#include "enemy.h"
#include "model_draw.h"
#include "model_motion.h"
#include "screen.h"
#include "stage_resources.h"

extern "C" int sprintf(char *out, const char *format, ...);

void startStageAnimals(int stage)
{
    StageAnimal *actor;
    AnimalSpawn *entry;
    int number = 0;
    entry = 0;
    switch (stage) {
    case 0:
        if (!stageLayout)
            entry = stage0Frogs;
        else
            entry = stage0Rodents;
        break;
    case 3:
        entry = stage3Animals;
        break;
    case 5:
        entry = stage5Animals;
        break;
    case 26:
        entry = stage26Animals;
        break;
    case 28:
        entry = stage28Animals;
        break;
    }
    if (entry) {
        for (;;) {
            if (entry->variant == 0xffff)
                break;
            sprintf(debugText, "Ani%02x", number);
            actor = (StageAnimal *)createTask(loadStageAnimal, 9350, sizeof(StageAnimal), debugText);
            actor->hopPhase = 0;
            actor->motion = 0;
            actor->phase = 0;
            actor->spawn = entry;
            actor->step = entry->route;
            ++entry;
            ++number;
        }
    }
}

void loadStageAnimal(void *task)
{
    StageAnimal *actor = (StageAnimal *)task;
    AnimalSpawn *entry = actor->spawn;
    switch (actor->phase) {
    case 0:
        actor->player = 0;
        actor->unknown278 = 0;
        actor->kind = animalModels[entry->variant].kind;
        ++actor->phase;
        zeroVector(&actor->lighting.rotation);
        break;
    case 1:
        if (!loadActorModel(&actor->lighting, animalModels[entry->variant].model, 0))
            break;
        readAnimalStep(actor);
        switch (actor->kind) {
        case StageCat:
            actor->update = updateCat;
            actor->speed = 7.0f;
            actor->floorOffset = 80.0f;
            break;
        case StageFrog:
            actor->update = updateFrog;
            actor->speed = 1.0f;
            actor->floorOffset = 5.0f;
            break;
        default:
            actor->update = updateRodent;
            actor->speed = 6.0f;
            actor->floorOffset = 5.0f;
            break;
        case StageBeetle:
            actor->update = updateBeetle;
            actor->floorOffset = 3.0f;
            actor->speed = 0.025f;
            break;
        }
        actor->alternate = drawStageAnimal;
        actor->group = 17;
        actor->phase = 0;
        break;
    }
}

void drawStageAnimal(void *task)
{
    StageAnimal *animal = (StageAnimal *)task;
    animal->lighting.rotation.y = wrapAngle(animal->lighting.rotation.y);
    animal->location.w = 1.0f;
    copyVector(&animal->lighting.position, &animal->location);
    copyVector(&animal->position, &animal->lighting.origin);
    if (positionIsActive(&animal->lighting.origin))
        drawActorModel(&animal->lighting, 3);
}

void releaseStageAnimal(void *task)
{
    StageAnimal *animal = (StageAnimal *)task;
    releaseActorModel(&animal->lighting);
    destroyTask(animal);
}

#define RETIRE_ANIMAL() \
    if (enemyShutdown) { \
        animal->update = releaseStageAnimal; \
        animal->alternate = 0; \
        return; \
    }

void updateRodent(void *task)
{
    StageAnimal *animal = (StageAnimal *)task;
    float distance, ground;
    RETIRE_ANIMAL();
    distance = sampleAnimalPlayers(animal);
    if (distance > 1000.0f)
        return;
    switch (animal->phase) {
    case 0:
        animal->timer = (short)(randomBelow(120) + 120);
        ++animal->phase;
    case 1:
        if (animal->timer-- > 0) {
            followAnimalRoute(animal);
        } else {
            ++animal->phase;
            playAnimalClip(animal, 0, 1);
            break;
        }
    case 2:
        if (animal->lighting.motionFlags & ReachedLastFrame) {
            animal->phase = 0;
            playAnimalClip(animal, 1, 0);
        }
        break;
    }
    if (!((animal->kind + renderFrame) & 31)) {
        ground = modelFloorHeight(&animal->location, animal->floorOffset);
        if (absoluteValue(animal->location.y - ground) < 70.0f)
            animal->location.y = ground;
    }
    advanceAnimalClip(animal);
    drawStageAnimal(task);
}

void updateCat(void *task)
{
    StageAnimal *animal = (StageAnimal *)task;
    float alert, distance;
    RETIRE_ANIMAL();
    distance = sampleAnimalPlayers(animal);
    if (distance > 1500.0f)
        return;
    switch (animal->phase) {
    case 0:
        playAnimalClip(animal, 0, 0);
        ++animal->phase;
    case 1:
        if (animal->nearestState & 0x20000002)
            alert = 80.0f;
        else
            alert = 200.0f;
        if (distance < alert) {
            playAnimalClip(animal, 2, 0);
            playActorSound(3130, animal);
            recordNoise(&animal->location, 1000000.0f);
            animal->timer = 120;
            ++animal->phase;
            if (animal->distance[0] > animal->distance[1])
                animal->player = 1;
            else
                animal->player = 0;
        }
        break;
    case 2:
        if (animal->timer-- > 0) {
            turnAnimal(animal, &playerActors[animal->player]->position, 0.07f, 0.06981317f);
            break;
        }
        animal->timer = (short)(randomBelow(120) + 1800);
        playAnimalClip(animal, 1, 0);
        ++animal->phase;
    case 3:
        followAnimalRoute(animal);
        if (animal->timer > 0) {
            --animal->timer;
            break;
        }
        animal->distance[0] = distanceXYZ(&animal->location, &playerActors[0]->position);
        if (gameFlags & SplitScreen) {
            animal->distance[1] = distanceXYZ(&animal->location, &playerActors[1]->position);
            if (animal->distance[0] < 200.0f || animal->distance[0] < 200.0f)
                break;
            animal->phase = 0;
        } else {
            if (animal->distance[0] < 200.0f)
                break;
            animal->phase = 0;
        }
        break;
    }
    if (!((animal->kind + renderFrame) & 15) || animal->phase == 3)
        animal->location.y = modelFloorHeight(&animal->location, animal->floorOffset);
    advanceAnimalClip(animal);
    drawStageAnimal(task);
}

void updateFrog(void *task)
{
    StageAnimal *animal = (StageAnimal *)task;
    float distance;
    RETIRE_ANIMAL();
    distance = sampleAnimalPlayers(animal);
    if (distance > 1000.0f)
        return;
    followAnimalRoute(animal);
    advanceAnimalClip(animal);
    drawStageAnimal(task);
}

void updateBeetle(void *task)
{
    StageAnimal *animal = (StageAnimal *)task;
    RETIRE_ANIMAL();
    followAnimalRoute(animal);
    advanceAnimalClip(animal);
    drawStageAnimal(task);
}
