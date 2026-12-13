#include "controller.h"
#include "effect_queue.h"
#include "legacy_files.h"
#include "model.h"
#include "recorded_frame.h"
#include "test_view.h"
#include <cmath>

static int host, online;
int onlineSessionActive() { return online; }
int isSessionHost() { return host; }
static Actor players[2], enemies[12];
Actor *playerActors[2] = {&players[0], &players[1]};
static int itemDraws, effects;
static Matrix4 world;
static ApiQuaternion latest;

ApiQuaternion::ApiQuaternion() {}
ApiVector4::ApiVector4(float a, float b, float c, float d)
{
    x = a;
    y = b;
    z = c;
    w = d;
}
ApiMatrix *apiIdentity(ApiMatrix *out)
{
    static_cast<Matrix4 &>(*out) = identity;
    return out;
}
ApiVector4 *apiNormalize4(ApiVector4 *out, const ApiVector4 *in)
{
    float length = std::sqrt(in->x*in->x + in->y*in->y + in->z*in->z + in->w*in->w);
    *out = ApiVector4(in->x/length, in->y/length, in->z/length, in->w/length);
    return out;
}

// The synthetic item turns 90 degrees about Z. Recording flips the Y axis.
ApiQuaternion *apiRotationFromMatrix(ApiQuaternion *out, const ApiMatrix *m)
{
    assert(m->rows[0].y == -1 && m->rows[1].x == 1 && m->rows[2].z == 1);
    assert(!m->rows[3].x && !m->rows[3].y && !m->rows[3].z && !m->rows[3].w);
    out->x = out->y = 0;
    out->w = std::sqrt(0.5f);
    out->z = -out->w;
    return out;
}

ApiMatrix *apiRotationMatrix(ApiMatrix *out, const ApiQuaternion *rotation)
{
    latest = *rotation;
    apiIdentity(out);
    out->rows[0].y = -1;
    out->rows[1].x = 1;
    out->rows[0].x = out->rows[1].y = 0;
    return out;
}

int SetTransform(TransformSlot slot, const Matrix4 *matrix)
{
    assert(slot == WorldSlot);
    world = *matrix;
    return 0;
}

void drawLegacyItem(int model)
{
    if (!itemDraws) {
        assert(model == 3 && latest.z == -23169.0f / 32767 && latest.w == -latest.z);
        assert(world.rows[0].y == -1 && world.rows[1].x == 1);
    } else {
        assert(model == 8 && world.rows[0].x == 1 && world.rows[0].y == 0);
    }
    assert(world.rows[3].x == 4 && world.rows[3].y == -2 && world.rows[3].z == 49);
    ++itemDraws;
}

void playRecordedEffect(LongEffect *effect)
{
    bool extended = effects < 7;
    int i = extended ? effects : effects - 7;
    assert(effect->type == (extended ? 0 : 11) && effect->option == i);
    assert(effect->value[0] == effectReadFrame && effect->value[2] == -i);
    if (extended)
        assert(effect->value[6] == 1000 + i);
    ++effects;
}

static void recordItems()
{
    ModelLighting item = {};
    auto &legacy = legacyItems[0];
    item.legacy = &legacy;
    item.transform = identity;
    item.transform.rows[0] = {0, 1, 0, 0};
    item.transform.rows[1] = {-1, 0, 0, 0};
    item.transform.rows[3] = {3.75f, 3.25f, 50.25f, 1};
    legacy.path = legacyFiles[3];
    online = host = 0;
    recordLegacyItem(&item);
    online = 1;
    recordLegacyItem(&item);
    host = 1;
    secondProjection = secondViewMatrix = identity;
    recordLegacyItem(&item);
    assert(!rotatedItemCount && !packedItemCount);
    secondProjection.rows[0].x = secondProjection.rows[1].y = secondProjection.rows[2].z = 0.01f;
    recordLegacyItem(&item);
    assert(rotatedItemCount == 1 && rotatedItems[0].model == 3);
    legacy.path = legacyFiles[8];
    recordLegacyItem(&item);
    assert(packedItemCount == 1 && packedItems[0].model == 8);
    legacy.path = legacyFiles[71];
    recordLegacyItem(&item);
    assert(packedItemCount == 1 && rotatedItemCount == 1);
}

static void roundTrip()
{
    static_assert(sizeof(RecordedFrame) == 264);
    for (effectWriteFrame = 0; effectWriteFrame < PlaybackFrames; ++effectWriteFrame) {
        clearRecordedEffects();
        recordItems();
        LongEffect event = {};
        for (int i = 0; i < 15; ++i) {
            event.option = i;
            event.value[0] = effectWriteFrame;
            event.value[2] = -i;
            event.value[6] = 1000 + i;
            if (i < 7) {
                event.type = 0;
                recordEffect(&event, 1);
            }
            event.type = 11;
            recordEffect(&event, 0);
        }
        packRecordedFrame();
        auto &frame = effectFrames[effectWriteFrame];
        assert(!frame.rotatedStart && frame.rotatedCount == 1);
        assert(frame.longStart == 1 && frame.longCount == 7);
        assert(frame.itemStart == 16 && frame.itemCount == 1);
        assert(frame.shortStart == 17 && frame.shortCount == 15);
        clearRecordedEffects();
        host = 0;
        packRecordedFrame();
        assert(frame.shortCount == 15);
    }
    recordedTimers[2] = 10;
    recordedTimers[31] = 300;
    for (effectReadFrame = 0; effectReadFrame < PlaybackFrames; ++effectReadFrame) {
        itemDraws = effects = 0;
        drawRecordedItems();
        playRecordedEffects();
        assert(itemDraws == 2 && effects == 22);
    }
    assert(!recordedTimers[2] && recordedTimers[31] == 100);
}

static void identifiers()
{
    for (int i = 0; i < 32; ++i)
        assert(allocateEffectId() == i);
    assert(allocateEffectId() == 255);
    freeEffectId(31);
    assert(allocateEffectId() == 31);
    stageActors.count = 12;
    for (int i = 0; i < 14; ++i) {
        Actor *actor;
        if (i < 2) {
            actor = &players[i];
            actor->playerIndex = i;
        } else {
            actor = stageActors.actors[i - 2] = &enemies[i - 2];
            actor->playerIndex = 255;
            actor->actorIndex = i - 2;
        }
        assert(effectActor(i) == actor && effectActorId(actor) == i && effectModelId(&actor->lighting) == i);
    }
    assert(effectActor(255) == &enemies[11]);
    ModelLighting unknown = {};
    assert(effectModelId(&unknown) == 0);
    Vec4 direction = {3, -4, 0, 0};
    short packed[3];
    packEffectDirection(packed, &direction);
    assert(packed[0] == 19660 && packed[1] == -26213 && !packed[2]);
    unpackEffectDirection(&direction, packed);
    assert(std::abs(direction.x - 0.6f) < 0.00004f && direction.w == 1);
}

int main()
{
    initView();
    identifiers();
    roundTrip();
}
