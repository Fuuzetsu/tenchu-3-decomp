#include "attachment.h"
#include "model_frame.h"
#include "model_motion.h"
#include "screen.h"
#include "test_view.h"
#include <initializer_list>

unsigned renderFrame, displayFlags;
ModelResource modelResources[ModelResourceCount];
Matrix4 boundsTransform;
static Actor actor;
static JointPose joints[34];
static EquipmentAttachment item;

static void segmentBounds()
{
    item.owner = &actor;
    item.parentModel = &actor.lighting;
    actor.lighting.joints = joints;
    actor.lighting.jointCount = 34;
    for (int i = 0; i < 34; ++i) {
        joints[i].world = identity;
        joints[i].world.rows[3] = {float(i), 3, 0, 1};
    }
    item.id = 1;
    item.trail[0][0] = {4, 5, 10, 1};
    item.trail[0][1] = {-2, 8, 7, 1};
    item.previousEndpoints[0] = {3, -2, 4, 1};
    item.previousEndpoints[1] = {1, 9, 30, 1};
    actor.damageFlags = 7;
    updateAttackSegment(&item);
    assert(actor.shape == 1 && actor.damage == 5 && !actor.damageFlags);
    assert(actor.segmentStart.x == -2 && actor.segmentStart.y == -2 && actor.segmentStart.z == 4);
    assert(actor.segmentEnd.x == 4 && actor.segmentEnd.y == 9 && actor.segmentEnd.z == 30);
    actor.damage = 9;
    actor.damageFlags = 2;
    actor.lighting.renderFlags = 0x1000000;
    updateAttackSegment(&item);
    assert(actor.damage == 9 && actor.damageFlags == 2 && !actor.lighting.renderFlags);
    assert(actor.segmentStart.y == 5 && actor.segmentStart.z == 7 && actor.segmentEnd.z == 10);

    actor.position = {10, 100, 20, 1};
    actor.radius = 5;
    actor.height = -60;
    for (int id : {0, 3}) {
        item.id = id;
        actor.lighting.renderFlags = 0x1090000;
        updateAttackSegment(&item);
        assert(actor.segmentStart.x == 5 && actor.segmentStart.y == 40 && actor.segmentStart.z == 15);
        assert(actor.segmentEnd.x == 15 && actor.segmentEnd.y == 100 && actor.segmentEnd.z == 25);
    }
    struct Pair { int mask, first, second; float scale; };
    Pair pairs[] = {
        {2, 15, 4, 1.5f}, {10, 19, 6, 1.5f}, {3, 13, 14, 1.8f}, {11, 17, 18, 1.8f},
        {4, 23, 24, 1.2f}, {12, 28, 29, 1.2f}, {5, 9, 11, 1.5f}, {6, 20, 11, 1}
    };
    item.id = 1;
    for (auto pair : pairs) {
        actor.lighting.renderFlags = 0x1000000 | (pair.mask << 16);
        updateAttackSegment(&item);
        assert(actor.shape == (pair.mask == 6 ? 2 : 1));
        assert(item.endpoints[0].x == pair.first && item.endpoints[1].w == 1);
        assert(item.endpoints[1].x == (pair.second - pair.first) * pair.scale + pair.first);
    }
    for (renderFrame = 0; renderFrame < 2; ++renderFrame) {
        actor.lighting.renderFlags = 0x80000;
        updateAttackSegment(&item);
        assert(item.endpoints[0].x == (renderFrame ? 15 : 19));
        for (int mode : {4, 5, 6, 7}) {
            item.mode = mode;
            bool primary = mode <= 5;
            for (int id : {2, 6, 7, 19, 20, 28}) {
                item.id = id;
                actor.segmentStart.x = -100;
                actor.lighting.renderFlags = 0x1000000;
                updateAttackSegment(&item);
                assert(actor.lighting.renderFlags == 0x1000000);
                assert(actor.segmentStart.x == (primary == bool(renderFrame) ? -2 : -100));
            }
            item.id = 34;
            item.children[1] = &item;
            for (int mask : {1, 9, 10}) {
                actor.segmentStart.x = -100;
                actor.lighting.renderFlags = 0x1000000 | (mask << 16);
                updateTwinSegment(&item);
                bool selected = mask == 1 ? primary : mask == 9 ? !primary : primary == bool(renderFrame);
                assert(actor.segmentStart.x == (selected ? -2 : -100));
                assert(!(actor.lighting.renderFlags & 0x1000000));
            }
            item.children[1] = nullptr;
        }
    }
    highlightModel(&actor.lighting);
    assert(actor.lighting.highlighted);
    boundsTransform = identity;
    boundsTransform.rows[3].y = 10;
    Vec4 v = {2, 0, 3, 1};
    applyBoundsTransform(&v);
    assert(v.x == 2 && v.y == 10 && v.z == 3 && v.w == 1);
}

static Matrix4 worlds[64];
static int ids[64], count;
ApiMatrix *apiRotateX(ApiMatrix *out, float angle)
{
    assert(angle == 3.1415927f);
    static_cast<Matrix4 &>(*out) = identity;
    out->rows[1].y = out->rows[2].z = -1;
    return out;
}
ApiMatrix *apiRotateY(ApiMatrix *out, float angle)
{
    assert(angle == 3.1415927f);
    static_cast<Matrix4 &>(*out) = identity;
    out->rows[0].x = out->rows[2].z = -1;
    return out;
}
int SetTransform(TransformSlot slot, const Matrix4 *matrix)
{
    assert(slot == WorldSlot && count < 64);
    worlds[count] = *matrix;
    return 0;
}
void drawLegacyItem(int id) { ids[count++] = id; }

static void remoteModels()
{
    queueRemoteEffect(nullptr, 95);
    for (int id : {95, 89, 90, 73, 77, 91, 99, 85, 105, 20})
        queueRemoteEffect(&actor.lighting, id);
    assert(remoteEffectCount == 11);
    drawRemoteEffects();
    int expected[] = {89, 89, 90, 90, 73, 73, 77, 77, 91, 91, 99, 99, 85, 86, 105, 106, 20};
    assert(!remoteEffectCount && count == 17);
    for (int i = 0; i < count; ++i) {
        assert(ids[i] == expected[i]);
        bool second = i >= 3 && (i & 1);
        assert(worlds[i].rows[3].x == (second ? 7 : i == 1 ? 4 : 5));
        assert(worlds[i].rows[3].y == -3);
        assert(worlds[i].rows[0].x == (second && i != 15 ? -1 : 1));
        assert(worlds[i].rows[1].y == (second && i != 3 && i != 15 ? -1 : 1));
    }
    count = 0;
    for (int i = 0; i < 33; ++i)
        queueRemoteEffect(&actor.lighting, 85);
    drawRemoteEffects();
    assert(!remoteEffectCount && count == 64);
}

int main()
{
    initView();
    segmentBounds();
    remoteModels();
}
