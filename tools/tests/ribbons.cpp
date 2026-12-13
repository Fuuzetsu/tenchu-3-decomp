#include "attachment.h"
#include "effect_render.h"
#include "screen.h"
#include "screen_capture.h"
#include "view.h"
#include <cassert>
#include <initializer_list>

extern int online, effectRoll;
void drawSolidStrip(int, unsigned) { assert(false); }
template <> void drawCaptureMesh<TriangleStrip, BlendOne>(int, unsigned) { assert(false); }
template <> void drawCaptureMesh<TriangleStrip, InverseSourceAlpha>(int, unsigned) { assert(false); }

static void nearValue(float value, float expected)
{
    assert(absoluteValue(value - expected) < 0.0002f);
}

static void solid(EquipmentAttachment &item)
{
    for (int id : {8, 20, 33}) {
        item.id = id;
        item.ribbon.history = 0;
        resetEffectQueue();
        updateSolidTrail(&item);
        assert(item.ribbon.history == 1 && item.ribbon.subdivisions == 8);
        nearValue(item.ribbon.inner[7].y, id == 20 ? 5 : id == 33 ? 1 : 8);
        assert(item.ribbon.tip[7].x == 0);
        updateSolidTrail(&item);
        assert(item.ribbon.history == 2 && item.ribbon.tip[7].x == 1);
        item.ribbon.history = 7;
        resetEffectQueue();
        updateSolidTrail(&item);
        assert(item.ribbon.history == 7 && item.ribbon.tip[7].x == 7);
        assert(effectCount[0] == 1 && effectWordCount[0] == 470 && !effectCount[1]);
        EffectWord *words = EFFECT_WORDS(0);
        assert(words[1].bits == EFFECT_ADDRESS(drawSolidStrip) && words[469].bits == 112);
        assert(words[24].bits == 0x1a707080 && words[28].bits == 0x707080);
        nearValue(words[21].scalar, 1.0f / 6);
        nearValue(words[22].scalar, -10);
        nearValue(words[21 + 110 * 4].scalar, 6.875f - 0.875f * 0.875f * 0.875f / 6);
    }
    resetEffectQueue();
    stageSignals = 1;
    updateSolidTrail(&item);
    assert(!item.ribbon.history && !effectCount[0]);
    stageSignals = 0;
}

static void captured(EquipmentAttachment &item)
{
    gameFlags = SplitScreen;
    const unsigned colors[] = {0xff5060b0, 0xff808080, 0xff5060b0, 0xd84e9450, 0x80404040};
    for (int id : {4, 5, 6, 7, 35}) {
        item.id = id;
        item.ribbon.history = 7;
        resetEffectQueue();
        updateCaptureTrail(&item);
        nearValue(item.ribbon.inner[0].y, 2);
        nearValue(item.ribbon.inner[7].y, 10);
        for (int view = 0; view < 2; ++view) {
            assert(effectCount[view] == 1 && effectWordCount[view] == 694);
            EffectWord *words = EFFECT_WORDS(view);
            assert(words[1].bits == (id == 35 ?
                EFFECT_ADDRESS((drawCaptureMesh<TriangleStrip, InverseSourceAlpha>)) :
                EFFECT_ADDRESS((drawCaptureMesh<TriangleStrip, BlendOne>))));
            assert(words[693].bits == 112 && words[24].bits == colors[id == 35 ? 4 : id - 4]);
            for (int i = 0; i < 112; ++i) {
                EffectWord *vertex = words + 21 + 6 * i;
                EffectWord *previous = i < 2 ? vertex : vertex - 12;
                nearValue(vertex[4].scalar, 160 * previous[0].scalar + 160 + view * 320);
                nearValue(vertex[5].scalar, 240 - 240 * previous[1].scalar);
            }
        }
    }
    online = 1;
    resetEffectQueue();
    drawCaptureTrail(&item);
    nearValue(EFFECT_WORDS(1)[25].scalar, 320 + 320.0f / 6);
    online = gameFlags = 0;
}

static void droplets(EquipmentAttachment &item)
{
    AttachmentBlood &drops = item.blood;
    item.parentModel->renderFlags = 0x6000000;
    effectRoll = 2;
    resetEffectQueue();
    updateAttachmentBlood(&item);
    assert(drops.timer[0] == 15 && drops.timer[1] == 2 && drops.tile[1] == 2);
    assert(drops.velocity[0].y == 4 && drops.position[0].y == 8.5f);
    assert(effectCount[0] == 20 && EFFECT_WORDS(0)[25].bits == 0x400000);
    resetEffectQueue();
    updateAttachmentBlood(&item);
    assert(drops.velocity[0].y == 4.5f && drops.position[0].y == 13);
    assert(drops.size[0] == 11 && drops.timer[0] == 14 && drops.alpha[0] == 150);
    assert(EFFECT_WORDS(0)[25].bits == 0x96400000);
    for (int i = 0; i < 14; ++i) {
        resetEffectQueue();
        updateAttachmentBlood(&item);
    }
    assert(!item.parentModel->renderFlags);
    for (auto phase : drops.phase)
        assert(!phase);
    effectRoll = -1;
}

static void sparks(EquipmentAttachment &item)
{
    assert(taskCount == 2);
    gameFlags = SplitScreen;
    effectRoll = 12;
    dynamicLightCount = 0;
    createTuba(&item);
    TubaSparks *effect = (TubaSparks *)taskHead->next;
    resetEffectQueue();
    runTasks(0);
    assert(effect->life == 119 && effect->timer[0] == 12);
    assert(dynamicLightCount == 1 && lights[48].position.x == 1 && lights[48].position.y == 1);
    nearValue(lights[48].color.x, 2.55f * 1.5f);
    assert(effectCount[0] == 1 && effectCount[1] == 1);
    assert(EFFECT_WORDS(0)[421].bits == 50 && EFFECT_WORDS(1)[24].bits == 0x96bef6ff);
    assert(EFFECT_WORDS(0)[28].bits == 0xb4bef6ff);
    resetEffectQueue();
    runTasks(1);
    assert(effect->life == 119 && dynamicLightCount == 1);
    effect->velocity[10].x = 5;
    resetEffectQueue();
    runTasks(0);
    nearValue(effect->velocity[0].y, -1.7f);
    nearValue(effect->velocity[10].x, 4.5f);
    nearValue(effect->head[10].x - effect->tail[10].x, 9);
    assert(effect->tailAlpha[0] == 140 && effect->tailAlpha[10] == 95);
    assert(effect->headAlpha[0] == 170 && effect->headAlpha[10] == 175);
    item.parentModel->renderFlags |= 0x10000000;
    resetEffectQueue();
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2 && !item.parentModel->renderFlags && !effectCount[0]);
    gameFlags = 0;
    effectRoll = -1;
}

void checkRibbons()
{
    EquipmentAttachment item = {};
    ModelLighting parent = {};
    item.parentModel = &parent;
    parent.renderFlags = 0x200000;
    for (int i = 0; i < 8; ++i) {
        item.trail[(8 - i) & 7][0] = {float(i), 0, 200, 1};
        item.trail[(8 - i) & 7][1] = {float(i), 10, 200, 1};
    }
    online = stageSignals = gameFlags = 0;
    firstViewMatrix = secondViewMatrix = firstProjection = secondProjection = identity;
    captureWidth = 640;
    captureHeight = 480;
    solid(item);
    captured(item);
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    droplets(item);
    sparks(item);
}
