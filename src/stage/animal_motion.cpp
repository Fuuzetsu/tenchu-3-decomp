#include "stage_animals.h"
#include "model_motion.h"
#include "screen.h"

float sampleAnimalPlayers(StageAnimal *animal)
{
    float nearest;
    animal->distance[0] = distanceXYZ(&animal->location, &playerActors[0]->position);
    animal->playerStates[0] = actorState(playerActors[0]);
    animal->nearestState = animal->playerStates[0];
    if (gameFlags & SplitScreen) {
        animal->distance[1] = distanceXYZ(&animal->location, &playerActors[1]->position);
        animal->playerStates[1] = actorState(playerActors[1]);
        if (animal->distance[0] < animal->distance[1]) {
            nearest = animal->distance[0];
        } else {
            nearest = animal->distance[1];
            animal->nearestState = animal->playerStates[1];
        }
    } else {
        animal->distance[1] = animal->distance[0];
        nearest = animal->distance[0];
    }
    return nearest;
}

int turnAnimal(StageAnimal *animal, const Vec4 *target, float rate, float tolerance)
{
    int done = 0;
    float delta;
    delta = headingTo(target, &animal->location) - animal->lighting.rotation.y;
    if (delta > 3.1415927f)
        delta -= 6.2831855f;
    else if (delta < -3.1415927f)
        delta += 6.2831855f;
    animal->lighting.rotation.y = delta * rate + animal->lighting.rotation.y;
    if (absoluteValue(delta) < tolerance)
        done = 1;
    return done;
}

void moveAnimalToward(StageAnimal *animal, const Vec4 *target, float speed)
{
    copyVector(&animal->previous, &animal->location);
    subtractVector(&animal->velocity, target, &animal->location);
    normalizeXYZ(&animal->velocity);
    scaleXYZInPlace(&animal->velocity, speed);
    animal->velocity.w = 0;
    addPosition(&animal->location, &animal->velocity);
}

void moveAnimalForward(StageAnimal *animal, float speed)
{
    copyVector(&animal->previous, &animal->location);
    animal->velocity.x = -sine(animal->lighting.rotation.y) * speed;
    animal->velocity.z = -cosine(animal->lighting.rotation.y) * speed;
    animal->velocity.y = 0;
    animal->velocity.w = 0;
    addPosition(&animal->location, &animal->velocity);
}

int animalInRange(StageAnimal *animal, const Vec4 *target, float radius)
{
    int reached = 0;
    animal->distanceSquared = horizontalDistanceSquared(target, &animal->location);
    if (animal->distanceSquared < radius * radius)
        reached = 1;
    return reached;
}

void playAnimalClip(StageAnimal *animal, int clip, int hold)
{
    int *clips = animalClips[animal->kind];
    initModelAnimation(&animal->lighting, animal->lighting.modelId, clips[clip]);
    if (hold)
        animal->lighting.motionFlags |= HoldFinalFrame;
    else
        animal->lighting.motionFlags &= ~HoldFinalFrame;
    advanceAnimalClip(animal);
}

void advanceAnimalClip(StageAnimal *animal)
{
    advanceModelAnimation(&animal->lighting);
}

int followAnimalLine(StageAnimal *animal, const Vec4 *target, float speed)
{
    int reached = 0;
    if (animalInRange(animal, target, speed)) {
        copyVector(&animal->location, target);
        reached = 1;
    } else {
        moveAnimalToward(animal, target, speed);
    }
    return reached;
}

int walkAnimalTo(StageAnimal *animal, const Vec4 *target, float rate, float speed)
{
    int reached = 0;
    turnAnimal(animal, target, rate, 0.034906585f);
    if (animalInRange(animal, target, 30.0f))
        reached = 1;
    else
        moveAnimalForward(animal, speed);
    return reached;
}

int hopFrogTo(StageAnimal *animal, const Vec4 *target)
{
    float floor;
    int arrived = 0;
    switch (animal->hopPhase) {
    case 0:
        playAnimalClip(animal, 0, 1);
        ++animal->hopPhase;
        // Start turning on the first frame of the hop.
    case 1:
        if (!turnAnimal(animal, target, 0.02f, 0.05235988f))
            break;
        playAnimalClip(animal, 1, 1);
        moveAnimalForward(animal, 2.0f);
        animal->velocity.y = -3.0f;
        ++animal->hopPhase;
        break;
    case 2:
        addPosition(&animal->location, &animal->velocity);
        animal->velocity.y += 0.25f;
        if (animal->velocity.y > 0) {
            floor = modelFloorHeight(&animal->location, 0);
            if (animal->location.y > floor - 4.0f) {
                animal->location.y = floor - 4.0f;
                playAnimalClip(animal, 2, 1);
                if (animalInRange(animal, target, 40.0f))
                    arrived = 1;
                animal->wait = (short)(randomBelow(4) + 4);
                ++animal->hopPhase;
            }
        }
        break;
    case 3:
        if (animal->wait-- > 0)
            break;
        animal->hopPhase = 0;
        break;
    }
    return arrived;
}
