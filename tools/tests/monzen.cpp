#include "../../src/results/result_task.h"
#include "area_loading.h"
#include "character.h"
#include "environment.h"
#include "fade.h"
#include "model_motion.h"
#include "sky.h"
#include "stage_control.h"
#include <cassert>
#include <cstdio>
#include <cstring>

struct Track {
    int frames, padding[3];
    Vec4 eyes[240], targets[240];
};

MissionStats missionStats[2];
BlockPool resourcePool;
StageMesh areaMeshes[8];
void *graphicsDevice;
static Camera camera;
Camera *primaryCamera = &camera;
static MonzenTask scene;
static ResultTask parent;
static Track track;
static unsigned char motion, geometry, doors[60912], textures;
static unsigned choice;
static int hero, opens, closes, draws, models, attached, released, freed, stopped, flashed;

ApiVector3::ApiVector3() {}
StageMesh::StageMesh() {}
StageMesh::~StageMesh() {}
void StageMesh::setName(const char *name) { assert(!std::strcmp(name, "stg_model\\monzenbarai\\")); }
int StageMesh::close() { ++closes; return 1; }
int StageMesh::open(void *device, const char *file)
{
    assert(device == graphicsDevice && !std::strcmp(file, "stg_model\\monzenbarai\\monzen.bgm"));
    return ++opens == 2;
}
void resetLights() {}
void loadStageLighting(int stage) { assert(stage == 34); }
void setEnvironment(int stage) { assert(stage == 250); }
int loadActorModel(ModelLighting *model, int id, int option)
{
    assert(model == &scene.actor && id == (hero == Rikimaru ? 2 : 6) && !option);
    return 1;
}
void initExternalMotion(ModelLighting *model, unsigned char *bank, unsigned index)
{
    assert(model == &scene.actor && bank == &motion && index == hero + 2u);
}
void setModelLights(ModelLighting *, unsigned short a, unsigned short b, unsigned short c,
                     unsigned short d, unsigned short ambient)
{
    assert(a == 1 && b == 2 && c == 3 && !d && !ambient);
}
void initStageDraw(StageDrawNode *node, StageMesh *mesh, int alternate)
{
    assert(node == &scene.stage && mesh == areaMeshes && !alternate);
}
void initLegacyItem(ModelLighting *model, const int *offset, unsigned variant, int file, signed char mode)
{
    bool left = model == &scene.leftDoor;
    assert((const void *)offset == doors + (left ? 0 : 0x77e0));
    assert(file == (left ? 487 : 488) && !variant && mode == 1);
}
void attachModel(ModelLighting *model, ModelLighting *actor, int joint, int mode)
{
    assert(actor == &scene.actor && !mode);
    assert(model == (attached ? &scene.rightDoor : &scene.leftDoor));
    assert(joint == (attached ? 7 : 5));
    ++attached;
}
void initBaseMotion(ModelLighting *, unsigned offset) { assert(!offset); }
void startSkyPreset(int preset) { assert(!preset && attached == 2); }
void stopSky() { ++stopped; }
void startFade(int ticks, FadeMode mode) { assert(ticks == 10 && mode == FromWhite); ++flashed; }
void resetAreaDraws() { ++draws; }
int submitModelNode(ModelDrawNode *node, int mode) { assert(node == &scene.stage && !mode); return 1; }
int advanceModelAnimation(ModelLighting *) { return 1; }
int drawActorModel(ModelLighting *actor, int mode)
{
    assert(actor == &scene.actor && mode == 2);
    ++models;
    return 1;
}
void updateModelBounds(ModelLighting *) {}
int drawModel(ModelLighting *door, int mode)
{
    assert(mode == 2 && (door == &scene.leftDoor || door == &scene.rightDoor));
    ++models;
    return 1;
}
void releaseLegacyModel(ModelLighting *model)
{
    assert(model == (released ? &scene.leftDoor : &scene.rightDoor));
    ++released;
}
void releaseActorModel(ModelLighting *actor) { assert(actor == &scene.actor && released == 2); ++released; }
void BlockPool::release(PoolAddress *handle)
{
    void *order[] = {&textures, doors, &geometry, &motion, &track};
    assert(freed < 5 && *handle == order[freed++]);
    *handle = 0;
}
void destroyTask(Task *task) { assert(task == &scene && stopped && freed == 5); ++stopped; }

static void play(int character, bool skip)
{
    hero = character;
    missionStats[0].character = hero;
    opens = closes = draws = models = attached = released = freed = stopped = flashed = 0;
    choice = 0;
    parent = {};
    scene = {};
    scene.screen = &parent;
    scene.choice = &choice;
    scene.motion = &motion;
    scene.scene = &geometry;
    scene.doors = doors;
    scene.textures = &textures;
    scene.camera = (unsigned char *)&track;
    scene.update = showMonzen;

    scene.update(&scene);
    assert(scene.phase == 2 && opens == 1 && camera.focalLength == 800);
    scene.update(&scene);
    assert(scene.phase == 3 && !parent.ready);
    scene.update(&scene);
    assert(scene.phase == 100 && !models && parent.ready && (scene.actor.motionFlags & 1));
    for (int i = 0; i < 240; ++i) {
        parent.skip = skip && i == 7;
        scene.update(&scene);
        int sample = parent.skip ? 239 : i;
        assert(!std::memcmp(&camera.eye, &track.eyes[sample], sizeof(Vec4)));
        assert(!std::memcmp(&camera.target, &track.targets[sample], sizeof(Vec4)));
        assert(draws == i && models == 3 * (i + 1));
        if (parent.skip)
            break;
    }
    assert(scene.phase == 5 && flashed == skip);
    if (!skip)
        assert(!scene.frames);
    choice = 1;
    scene.update(&scene);
    assert(!freed && scene.update != showMonzen);
    scene.update(&scene);
    assert(stopped == 2 && closes == 2 && released == 3 && freed == 5);
}

int main(int argc, char **)
{
    if (argc > 1) {
        assert(std::fread(&track, 1, sizeof(track), stdin) == sizeof(track));
        assert(track.frames == 240);
    } else {
        track.frames = 240;
        for (int i = 0; i < 239; ++i) {
            track.eyes[i] = {(float)i, 1, 2, 1};
            track.targets[i] = {3, (float)-i, 4, 1};
        }
        track.eyes[239] = {244.99973f, 50.794762f, -722.23798f, 1};
        track.targets[239] = {50.957573f, -331.05106f, -162.213f, 1};
    }
    for (int character = Rikimaru; character <= Ayame; ++character) {
        play(character, false);
        play(character, true);
    }
}
