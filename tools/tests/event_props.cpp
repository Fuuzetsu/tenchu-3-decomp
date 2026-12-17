#include "event_props.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage_props.h"
#include "test_view.h"
#include <initializer_list>

unsigned missionFlags;
static int objectBank, effectBank;
unsigned char *stageObjectData = (unsigned char *)&objectBank;
unsigned char *stageEffectData = (unsigned char *)&effectBank;
static Actor actor;
static EventManager scene;
static EventProp prop;
static int fileSeen, modeSeen, advances, bounds, releases;
static const int *bank;
static Task *removed;
static int lightSlot;
static LightPreset loaded;

void initLegacyItem(ModelLighting *model, const int *data, unsigned variant, int file, signed char mode)
{
    assert(model == &prop.model && variant == 0 && mode == (data == &objectBank));
    bank = data;
    fileSeen = file;
}

void initBaseMotion(ModelLighting *model, unsigned offset) { assert(model == &prop.model && !offset); }
void attachModel(ModelLighting *model, ModelLighting *parent, int joint, int mode)
{
    assert(model == &prop.model && parent == &actor.lighting && joint == 17 && mode == 0);
}
int advanceModelAnimation(ModelLighting *) { return ++advances; }
void updateModelBounds(ModelLighting *) { ++bounds; }
int drawModel(ModelLighting *model, int mode)
{
    assert(model == &prop.model);
    return modeSeen = mode;
}
void releaseLegacyModel(ModelLighting *model) { assert(model == &prop.model); ++releases; }
void destroyTask(Task *task) { removed = task; }

ApiMatrix *apiTranslation(ApiMatrix *out, float x, float y, float z)
{
    static_cast<Matrix4 &>(*out) = identity;
    out->rows[3] = {x, y, z, 1};
    return out;
}
void attachmentMatrix(Matrix4 *out, ModelLighting *parent, int joint, int mode)
{
    assert(parent == &actor.lighting && joint == 5 && mode == 0);
    *out = identity;
    out->rows[3] = {8, 9, 10, 1};
}
int loadLight(int slot, const LightPreset *data)
{
    loaded = *data;
    return lightSlot = slot;
}
int enableLight(int slot, int enabled)
{
    assert(enabled == 0);
    return lightSlot = -slot;
}

static void start(const EventPropType &type)
{
    prop = {};
    prop.actor = &actor;
    prop.file = type.file;
    prop.effect = type.effect;
    prop.joint = 17;
    prop.update = type.callback;
    missionFlags = SceneRunning;
    removed = nullptr;
    releases = modeSeen = advances = bounds = 0;
}

static void finish()
{
    prop.update(&prop);
    assert(prop.phase == 0 && !prop.alternate && prop.update == releaseEventProp);
    assert(!removed && !releases);
    prop.update(&prop);
    assert(releases == 1 && !removed);
    prop.update(&prop);
    assert(releases == 1 && removed == &prop);
}

int main()
{
    initView();
    assert(eventPropTypes[5][0] && eventPropTypes[5][0] == eventPropTypes[5][1]);
    assert(eventPropTypes[16][0] && eventPropTypes[16][0] == eventPropTypes[28][0]);
    for (int i = 0; i < 4; ++i)
        actor.lighting.nearest[i] = 30 + i;
    actor.lighting.ambientIndex = 21;
    start(eventPropTypes[0][2][1]);
    prop.update(&prop);
    assert(modeSeen == 2 && advances == 1 && !bounds && bank == nullptr && fileSeen == 73);
    for (int i = 0; i < 4; ++i)
        assert(prop.model.nearest[i] == 30 + i);
    assert(prop.model.ambientIndex == 21);
    missionFlags = 0;
    finish();

    for (bool layered : {false, true}) {
        start(layered ? eventPropTypes[3][1][0] : eventPropTypes[30][1][0]);
        prop.update(&prop);
        assert(bank == (layered ? &objectBank : &effectBank));
        assert(!advances && prop.phase == 1 && prop.alternate == drawAttachedProp);
        prop.state = PropActive;
        prop.update(&prop);
        assert(modeSeen == (layered ? 0x7000 : 0x800) && advances == 1 && bounds == 1);
        prop.alternate(&prop);
        assert(modeSeen == 0x800 && advances == 2 && bounds == 2);
        prop.state = PropFinished;
        finish();
        start(eventPropTypes[0][1][0]);
        prop.update(&prop);
        missionFlags = 0;
        finish();
        assert(!advances);
    }
    for (bool global : {false, true}) {
        start(eventPropTypes[1][1][0]);
        if (global) {
            prop.update = drawSceneProp;
            prop.manager = &scene;
        }
        prop.index = 2;
        prop.placement = {3, -1, 7, 0.75f};
        signed char &state = global ? scene.propState[2] : actor.propState[2];
        prop.update(&prop);
        assert(!advances && prop.model.position.x == 3 && prop.model.position.y == -1);
        assert(prop.model.position.z == 7 && prop.model.rotation.y == 0.75f);
        state = PropActive;
        prop.alternate(&prop);
        assert(modeSeen == 0x800 && advances == 1 && bounds == 1);
        state = PropHidden;
        prop.update(&prop);
        assert(advances == 1);
        state = PropFinished;
        finish();
    }

    EventPropLight light = {};
    light.index = 11;
    light.joint = 7;
    light.actor = &actor;
    light.offset = {1, 2, 3, 1};
    light.red = 0.25f;
    light.green = 0.5f;
    light.blue = 1;
    light.radius = 80;
    removed = nullptr;
    updatePropLight(&light);
    assert(!lightSlot && !removed);
    light.state = PropActive;
    updatePropLight(&light);
    assert(lightSlot == 11 && loaded.x == 9 && loaded.y == 11 && loaded.z == 13);
    assert(loaded.red == 0.25f && loaded.green == 0.5f && loaded.blue == 1);
    assert(loaded.enabled && !loaded.mode && !loaded.flags && loaded.radius == 80);
    missionFlags = 0;
    updatePropLight(&light);
    assert(removed == &light && lightSlot == -11);
}
