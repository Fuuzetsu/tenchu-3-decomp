#include "stage_animals.h"
#include "screen.h"

void readAnimalStep(StageAnimal *animal)
{
    AnimalStep *step = animal->step;
    ++animal->step;
    switch (step->command) {
    case PlaceAnimal:
        animal->location.x = (float)step->a;
        animal->location.y = (float)step->b;
        animal->location.z = (float)step->c;
        animal->location.w = 1.0f;
        animal->motion = NextAnimalCommand;
        playAnimalClip(animal, 0, 0);
        break;
    case RotateAnimal:
        animal->lighting.rotation.x = step->a * 0.017453292f;
        animal->lighting.rotation.y = step->b * 0.017453292f;
        animal->lighting.rotation.z = step->c * 0.017453292f;
        animal->location.w = 1.0f;
        animal->motion = NextAnimalCommand;
        playAnimalClip(animal, 0, 0);
        break;
    case PauseAnimal:
        animal->motion = RestAnimal;
        animal->wait = (short)step->a;
        playAnimalClip(animal, 0, 0);
        break;
    case WalkAnimal:
        animal->target.x = (float)step->a;
        animal->target.z = (float)step->b;
        if (animal->kind == StageFrog) {
            animal->motion = HopToPoint;
        } else {
            animal->motion = FollowGround;
            playAnimalClip(animal, 1, 0);
        }
        break;
    case MoveAnimal:
        playAnimalClip(animal, 1, 0);
        animal->target.x = (float)step->a;
        animal->target.y = (float)step->b;
        animal->target.z = (float)step->c;
        animal->motion = FollowLine;
        break;
    case AwaitPlayer:
        playAnimalClip(animal, 0, 0);
        animal->motion = WaitForApproach;
        break;
    case RepeatRoute:
        animal->step = &animal->spawn->route[step->a];
        animal->motion = NextAnimalCommand;
        break;
    }
}

void followAnimalRoute(StageAnimal *animal)
{
    switch (animal->motion) {
    case FollowGround:
        if (!walkAnimalTo(animal, &animal->target, 0.09f, animal->speed))
            break;
        readAnimalStep(animal);
        break;
    case HopToPoint:
        if (!hopFrogTo(animal, &animal->target))
            break;
        readAnimalStep(animal);
        break;
    case FollowLine:
        if (!followAnimalLine(animal, &animal->target, animal->speed))
            break;
        readAnimalStep(animal);
        break;
    case RestAnimal:
        if (--animal->wait > 0)
            break;
        readAnimalStep(animal);
        break;
    case WaitForApproach:
        animal->distance[0] = distanceXYZ(&animal->location, &playerActors[0]->position);
        if (gameFlags & SplitScreen) {
            animal->distance[1] = distanceXYZ(&animal->location, &playerActors[1]->position);
            // The original compares the first player's distance twice.
            if (animal->distance[0] < 200.0f || animal->distance[0] < 200.0f)
                readAnimalStep(animal);
            break;
        }
        if (animal->distance[0] > 200.0f)
            break;
        readAnimalStep(animal);
        break;
    case NextAnimalCommand:
        readAnimalStep(animal);
        break;
    }
}
