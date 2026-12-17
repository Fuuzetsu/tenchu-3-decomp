#include "stage_animals.h"
#include "actor_events.h"
#include "model_motion.h"
#include "screen.h"
#include "test_vectors.h"
#include <cstring>

static StageAnimal animals[5];
static Actor players[2];
Actor *playerActors[2] = {&players[0], &players[1]};
char debugText[256];
unsigned short stageLayout;
int enemyShutdown;
unsigned gameFlags, renderFrame;
static int created, ready, destroyed, released, drawn, advanced, clip, noises, sounds;
static float floorLevel;

Task *createTask(TaskCallback update, short priority, unsigned bytes, const char *name)
{
    assert(update == loadStageAnimal && bytes == sizeof(StageAnimal) && priority == 9350);
    assert(created < 5 && !std::strncmp(name, "Ani0", 4) && name[4] == '0' + created);
    StageAnimal &animal = animals[created++];
    animal = {};
    animal.update = update;
    return &animal;
}
int loadActorModel(ModelLighting *model, int id, int option)
{
    assert(!option && ((id >= 73 && id <= 77) || id == 82));
    model->modelId = id;
    return ready;
}
void initModelAnimation(ModelLighting *model, int bank, int offset)
{
    assert(bank == model->modelId && offset >= 2 && offset <= 4);
    clip = offset;
    model->motionFlags = 0;
}
int advanceModelAnimation(ModelLighting *) { return ++advanced; }
void destroyTask(Task *) { ++destroyed; }
void releaseActorModel(ModelLighting *) { ++released; }
unsigned char positionIsActive(const Vec4 *) { return 1; }
int drawActorModel(ModelLighting *, int mode) { assert(mode == 3); return ++drawn; }
int randomBelow(int limit) { return limit - 1; }
float modelFloorHeight(const Vec4 *, float) { return floorLevel; }
void playActorSound(unsigned short sound, CollisionBody *) { assert(sound == 3130); ++sounds; }
void recordNoise(const Vec4 *, float rangeSquared)
{
    assert(rangeSquared == 1000000);
    ++noises;
}

static StageAnimal &start(int stage, int count, int layout = 0)
{
    stageLayout = layout;
    created = 0;
    startStageAnimals(stage);
    assert(created == count);
    for (int i = 0; i < created; ++i) {
        StageAnimal *animal = &animals[i];
        AnimalStep *route = animal->spawn->route;
        assert(animal->step == route && route->command == PlaceAnimal);
        ready = 0;
        animal->update(animal);
        animal->update(animal);
        assert(animal->phase == 1 && animal->update == loadStageAnimal);
        ready = 1;
        animal->update(animal);
        assert(!animal->phase && animal->group == 17 && animal->alternate == drawStageAnimal);
        assert(animal->step == route + 1 && animal->motion == NextAnimalCommand);
        assert(animal->location.x == route->a && animal->location.y == route->b && animal->location.z == route->c);
        for (int j = 1; j < 12; ++j) {
            assert(route[j].command == WalkAnimal || route[j].command == RotateAnimal ||
                   route[j].command == MoveAnimal || route[j].command == RepeatRoute);
            if (route[j].command == RepeatRoute) {
                assert(route[j].a > 0 && route[j].a < j);
                animal->step = &route[j];
                readAnimalStep(animal);
                assert(animal->step == route + route[j].a);
                animal->step = route + 1;
                break;
            }
            assert(j != 11);
        }
    }
    return animals[0];
}

static void loading()
{
    startStageAnimals(1);
    assert(!created);
    assert(start(0, 2).update == updateFrog);
    assert(start(0, 1, 1).update == updateRodent);
    assert(start(3, 2).update == updateCat);
    assert(start(5, 5).update == updateRodent && animals[4].update == updateCat);
    assert(start(26, 1).update == updateBeetle);
    assert(start(28, 1).update == updateRodent);
}

static void reaction()
{
    StageAnimal &cat = start(3, 2);
    cat.location = {};
    players[0].position = {200, 0, 0};
    updateCat(&cat);
    assert(!sounds && cat.phase == 1);
    players[0].position.x = 80;
    players[0].stateFlags = 2;
    updateCat(&cat);
    assert(!sounds && cat.phase == 1);
    gameFlags = SplitScreen;
    players[1].position.x = 79;
    updateCat(&cat);
    assert(cat.player == 1 && sounds == 1 && noises == 1 && clip == 3);
    assert(cat.phase == 2 && cat.timer == 120);
    for (int i = 0; i < 120; ++i)
        updateCat(&cat);
    assert(!cat.timer && cat.phase == 2);
    updateCat(&cat);
    assert(cat.phase == 3 && cat.timer == 1918 && cat.motion == FollowGround);
    players[0].position.x = 300;
    cat.timer = 0;
    updateCat(&cat);
    assert(!cat.phase && cat.distance[1] < 200);
    cat.motion = WaitForApproach;
    followAnimalRoute(&cat);
    assert(cat.motion == WaitForApproach);
    players[0].position.x = 100;
    followAnimalRoute(&cat);
    assert(cat.motion == FollowGround);
    gameFlags = players[0].stateFlags = 0;
}

static void hopping()
{
    StageAnimal &frog = start(0, 2);
    frog.location = {0, -4, 0};
    players[0].position.x = 1200;
    updateFrog(&frog);
    assert(frog.motion == NextAnimalCommand);
    players[0].position.x = 0;
    updateFrog(&frog);
    assert(frog.motion == HopToPoint);
    frog.target = {0, -4, -50};
    updateFrog(&frog);
    assert(frog.hopPhase == 2 && frog.velocity.y == -3 && frog.location.z == -2);
    for (int i = 0; i < 25; ++i)
        updateFrog(&frog);
    assert(frog.location.y == -4 && frog.hopPhase == 2);
    updateFrog(&frog);
    assert(frog.hopPhase == 3 && frog.wait == 7 && frog.location.y == -4 && clip == 3);
    assert(frog.location.z == -54 && frog.step == frog.spawn->route + 3);
    for (int i = 0; i < 7; ++i)
        updateFrog(&frog);
    assert(!frog.wait && frog.hopPhase == 3);
    updateFrog(&frog);
    assert(!frog.hopPhase && frog.wait == -1);
}

static void groundAndFlight()
{
    StageAnimal &rodent = start(0, 1, 1);
    rodent.location = {0, 70, 0};
    renderFrame = 30;
    updateRodent(&rodent);
    assert(rodent.phase == 1 && rodent.timer == 238 && rodent.location.y == 70);
    rodent.location.y = 69;
    rodent.timer = 0;
    updateRodent(&rodent);
    assert(rodent.phase == 2 && rodent.location.y == 0 && clip == 3);
    assert(rodent.lighting.motionFlags & HoldFinalFrame);
    rodent.lighting.motionFlags |= ReachedLastFrame;
    updateRodent(&rodent);
    assert(!rodent.phase && clip == 2 && !(rodent.lighting.motionFlags & HoldFinalFrame));

    StageAnimal &beetle = start(26, 1);
    updateBeetle(&beetle);
    assert(beetle.lighting.rotation.x < -1.57f && beetle.motion == NextAnimalCommand);
    updateBeetle(&beetle);
    assert(beetle.motion == FollowLine && beetle.target.y == -337);
    updateBeetle(&beetle);
    assert(beetle.location.y < -187 && beetle.location.y > -188);
    beetle.location.x = beetle.target.x;
    beetle.location.z = beetle.target.z;
    updateBeetle(&beetle);
    assert(beetle.location.y == -337 && beetle.step == beetle.spawn->route + 2);
    assert(beetle.motion == NextAnimalCommand);
    enemyShutdown = 1;
    beetle.update(&beetle);
    assert(beetle.update == releaseStageAnimal && !beetle.alternate);
    beetle.update(&beetle);
    assert(released == 1 && destroyed == 1);
}

int main()
{
    loading();
    reaction();
    hopping();
    groundAndFlight();
}
