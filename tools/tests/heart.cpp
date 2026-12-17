#include "stealth.h"
#include "actor_events.h"
#include "model_draw.h"
#include "model_motion.h"
#include "screen.h"
#include "settings.h"
#include "test_view.h"
#include "test_vectors.h"
#include "view.h"
#include <cstring>

static Camera camera;
Camera *primaryCamera = &camera;
unsigned short regionalEffectMode;
unsigned gameFlags, stageSignals;
static Actor actor;
static HeartEffect heart;
static int allocations, draws, bounds, cuts, resets, advances, releases, destructions;
static bool full;

Task *createTask(TaskCallback update, short priority, unsigned size, const char *name)
{
    assert(size == sizeof(heart) && update == updateHeart && priority == 20000 && !std::strcmp(name, "Heart"));
    ++allocations;
    if (full)
        return nullptr;
    heart = {};
    heart.update = update;
    return &heart;
}
void destroyTask(Task *task) { assert(task == &heart); ++destructions; }
void initLegacyItem(ModelLighting *model, const int *offset, unsigned variant, int file, signed char mode)
{
    assert(model == &heart.model && !offset && !variant && file == 70 && !mode);
}
void attachModel(ModelLighting *model, ModelLighting *parent, int joint, int mode)
{
    assert(parent == &actor.lighting && joint == 8 && !mode);
    model->parent = parent;
    model->parentJoint = joint;
    model->attachmentMode = mode;
}
void attachmentMatrix(Matrix4 *out, ModelLighting *parent, int joint, int mode)
{
    assert(parent == &actor.lighting && joint == 8 && !mode);
    *out = identity;
}
void initBaseMotion(ModelLighting *model, unsigned offset)
{
    assert(model == &heart.model && !offset && model->viewDetail[0] == 128 && model->viewDetail[1] == 128);
}
void jointPosition(Vec4 *out, ModelLighting *model, int joint)
{
    assert(model == &actor.lighting && joint == 5);
    *out = {0, 0, 10, 1};
}
void resetJointWorld(ModelLighting *model) { assert(model == &heart.model); ++resets; }
int advanceModelAnimation(ModelLighting *model) { assert(model == &heart.model); return ++advances; }
void updateModelBounds(ModelLighting *model) { assert(model == &heart.model); ++bounds; }
int drawModel(ModelLighting *model, int mode)
{
    assert(model == &heart.model && mode == 0x1002);
    return ++draws;
}
void releaseLegacyModel(ModelLighting *model) { assert(model == &heart.model); ++releases; }
float randomUnit() { return 0; }
int randomBelow(int limit) { assert(limit == 40); return 0; }
void createCutEffect(Actor *a, ModelLighting *model, unsigned short joint, Vec4 *direction, short flags)
{
    assert(a == &actor && model == &actor.lighting && joint == 5 && !flags);
    assert(!direction->x && !direction->y && direction->z == -1);
    ++cuts;
}

static void run(int region)
{
    regionalEffectMode = region;
    gameFlags = region & 1 ? Timing50Hz : 0;
    stageSignals = 0;
    allocations = draws = bounds = cuts = resets = advances = releases = destructions = 0;
    actor.action = 72;
    Task *task = createHeart(&actor, 8, 100);
    if (region == 4) {
        assert(!task && !allocations);
        return;
    }
    assert(task == &heart && allocations == 1);
    assert(heart.remaining == (region & 1 ? 83 : 100));
    bool visible = region <= 1;
    for (int frame = 0; frame < 45; ++frame) {
        task->update(task);
        assert(heart.phase == 2 && task->alternate == redrawHeart);
        float pulse = frame % 44 == 0 ? 1.2f : frame == 1 ? 1.18f : frame == 2 ? 1.16f : 1;
        assert(heart.model.transform.rows[0].x == pulse && heart.model.transform.rows[3].y == 4);
        assert(cuts == (visible ? 1 + frame / 11 : 0));
    }
    task->alternate(task);
    assert(draws == (visible ? 46 : 0) && bounds == (visible ? 46 : 45));
    assert(resets == 45 && advances == visible);
    if (region == 0)
        stageSignals = EndStage;
    else if (region == 1)
        ++actor.action;
    else
        heart.remaining = 1;
    task->update(task);
    assert(heart.phase == 100 && !task->alternate && !releases);
    task->update(task);
    assert(heart.phase == 101 && releases == 1 && !destructions);
    task->update(task);
    assert(destructions == 1);
}

int main()
{
    initView();
    for (int region = 0; region <= 4; ++region)
        run(region);
    full = true;
    regionalEffectMode = 0;
    assert(!createHeart(&actor, 8, 10) && allocations == 1);
}
