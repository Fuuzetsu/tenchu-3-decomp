#include "ayame_scene.h"
#include "view.h"
#include "test_view.h"
#include "effect_render.h"
#include "environment.h"
#include "block_pool.h"
#include <cassert>
#include <cmath>

ViewState primaryView;
ViewState *activeView = &primaryView;
int modelPacketBank;
FogColorBytes savedFogColor;
static float heights[400];
SpritePacket *spriteBuffer = (SpritePacket *)heights;
unsigned repeatButtons[2];

int randomBelow(int) { return 0; }
float randomUnit() { return 0.5f; }

ApiVector3 *apiCross3(ApiVector3 *out, const ApiVector3 *a, const ApiVector3 *b)
{
    *out = ApiVector3(a->y * b->z - a->z * b->y,
                      a->z * b->x - a->x * b->z,
                      a->x * b->y - a->y * b->x);
    return out;
}

ApiMatrix *apiIdentity(ApiMatrix *out)
{
    static_cast<Matrix4 &>(*out) = identity;
    return out;
}

ApiMatrix *apiRotateX(ApiMatrix *out, float angle) { assert(!angle); return apiIdentity(out); }
ApiMatrix *apiRotateY(ApiMatrix *out, float angle) { assert(!angle); return apiIdentity(out); }
ApiMatrix *apiRotateZ(ApiMatrix *out, float angle) { assert(!angle); return apiIdentity(out); }
ApiMatrix *apiTranslation(ApiMatrix *out, float x, float y, float z)
{
    apiIdentity(out);
    out->rows[3] = {x, y, z, 1};
    return out;
}

template <> void drawTextureMesh<TriangleFan, InverseSourceAlpha>(int, unsigned) {}
template <> void drawTextureQuad<InverseSourceAlpha>(int, unsigned) {}

static float uv(int index)
{
    if (index == 0)
        return 0;
    if (index == 64)
        return 1;
    return (index * 4 - 1) / 254.0f;
}

static void checkGrid(float offset)
{
    assert(effectCount[0] == 1024 && effectWordCount[0] == 95232);
    assert(!effectCount[1] && !effectWordCount[1]);
    for (int i = 0; i < 1024; ++i) {
        assert(effectOffsets[i] == i * 93);
        const EffectWord *cmd = effectWords + effectOffsets[i];
        assert(cmd[0].bits == 93 && cmd[92].bits == 10);
        assert(cmd[1].bits == EFFECT_ADDRESS((drawTextureMesh<TriangleFan, InverseSourceAlpha>)));
        assert(cmd[2].scalar == 0 && cmd[3].bits == 47);
        assert(cmd[4].bits == TextureFormat && cmd[5].bits == 28);
        for (int j = 0; j < 16; ++j)
            assert(cmd[6 + j].scalar == identity.elements[j / 4][j % 4]);
        const int dx[] = {0, -1, 0, 1, 1, 1, 0, -1, -1, -1};
        const int dy[] = {0, -1, -1, -1, 0, 1, 1, 1, 0, -1};
        for (int j = 0; j < 10; ++j) {
            int col = (i % 32) * 2 + 1 + dx[j], row = (i / 32) * 2 + 1 + dy[j];
            const EffectWord *p = cmd + 22 + 7 * j;
            assert(p[0].scalar == col * 4 - 128 + offset - 1728 && p[1].scalar == -3872);
            assert(p[2].scalar == 0.99999994f && p[3].scalar == 1);
            assert(p[4].bits == 0x80808080 && p[5].scalar == uv(col) && p[6].scalar == uv(row));
        }
    }
}

static void checkRipples(Water *water)
{
    Ripple *a = addRipple(water, 33, 33, 2, 64, 256, 16, 0);
    Ripple *b = addRipple(water, 33, 33, 3, 64, 256, 16, 0.25f);
    assert(a->delay == 3 && b->delay == 3);
    water->clearHeights = 1;
    water->points[0][0].y = 7;
    for (int i = 0; i < 3; ++i)
        updateRipple(water, a, heights);
    assert(water->clearHeights && water->points[0][0].y == 7 && !a->radius);
    b->delay = 0;
    a->phase = b->phase = 64;
    updateRipple(water, a, heights);
    assert(!water->clearHeights && water->points[0][0].y == 0);
    assert(water->points[32][32].y == 2 && a->radius == 16 && a->phase == 66);
    updateRipple(water, b, heights);
    assert(water->points[32][32].y == 5 && b->amplitude == 2.75f);
    updateWaterNormals(water);
    updateWaterUVs(water);
    assert(water->texcoords[32][31].u != 156 / 512.0f);
    a->radius = 267 * 16;
    updateRipple(water, a, heights);
    assert(a->active);
    updateRipple(water, a, heights);
    assert(!a->active);
    for (int i = 0; i < 4; ++i)
        updateRipple(water, b, heights);
    assert(!b->active && b->amplitude == -0.75f);
    for (int i = 0; i < 24; ++i)
        assert(addRipple(water, 0, 0, 0, 0, 0, 0, 0) == &water->ripples[i]);
    assert(!acquireRipple(water));
    for (auto &r : water->ripples)
        r.active = 0;
}

static void checkDrops(Water *water, AyameScene &owner)
{
    resetWaterDelay();
    resetEffectQueue();
    Vec4 start = {0, -64, 0, 1}, end = {16, 0, -4, 1};
    owner.splash = {35, 32, 4, 50, 256, 13, 0.5f};
    WaterDrop *drop = addWaterDrop(water, &start, &end, &owner.splash);
    runTasks(0);
    assert(drop->active && drop->position.y == -32 && drop->position.x == 8);
    assert(drop->tail.y == -384 && drop->tail.x == -80);
    assert(effectCount[0] == 20 && effectWordCount[0] == 920);
    for (int i = 0; i < 20; ++i) {
        const EffectWord *cmd = effectWords + effectOffsets[i];
        assert(cmd[0].bits == 46 && cmd[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        assert(cmd[3].bits == 47 && cmd[4].bits == WorldTextureFormat && cmd[5].bits == 24);
        assert(std::fabs(cmd[19].scalar - (32 + i * 64.0f / 9)) < 0.001f);
        assert(cmd[22].scalar == (i - 80) / 16.0f);
        for (int j = 0; j < 4; ++j)
            assert(cmd[25 + j * 6].bits == (55u - i * 2) * 0x1000000 + 0xffffff);
    }
    resetEffectQueue();
    runTasks(1);
    assert(effectCount[0] == 20 && drop->position.y == -32);
    resetEffectQueue();
    runTasks(0);
    assert(!drop->active && !effectCount[0]);
    assert(water->ripples[0].active && water->ripples[0].column == 35);
    assert(water->ripples[0].period == 50 && water->ripples[0].speed == 13);
    owner.flags = 0x10004;
    runTasks(0);
    assert(owner.flags == 4 && !drop->active && water->ripples[1].active);
    assert(water->ripples[1].amplitude == 4 && !effectCount[0]);
    for (int i = 0; i < 10; ++i)
        assert(addWaterDrop(water, &start, &end, &owner.splash) == &water->drops[i]);
    assert(!addWaterDrop(water, &start, &end, &owner.splash));
}

void checkAyameScene();
void checkPause();

int main()
{
    initView();
    primaryView.viewProjection = identity;
    alignas(16) static unsigned char memory[1024 * 1024], bitmap[512];
    static Allocation records[64];
    resourcePool.init(memory, sizeof(memory), bitmap, 256, records, 64);
    initTasks();
    AyameScene owner = {};
    Water *water = createWater(&identity, &owner);
    assert(water && taskCount == 3);
    runTasks(0);
    assert(water->phase == 2 && water->fade == 1);
    runTasks(0);
    assert(water->phase == 4 && !water->fade);
    runTasks(0);
    assert(water->update == updateWater && water->alternate == redrawWater);
    for (int i = 0; i < 236; ++i)
        runTasks(0);
    assert(!effectCount[0] && water->frame == 236 && water->phase == 3);
    runTasks(1);
    assert(water->frame == 236);
    checkGrid(0);
    resetEffectQueue();
    modelPacketBank = 1;
    primaryView.viewProjection.rows[3].x = 16;
    runTasks(0);
    assert(water->frame == 237);
    checkGrid(16);
    checkRipples(water);
    checkDrops(water, owner);
    closeWater(water);
    runTasks(0);
    assert(taskCount == 2);
    checkAyameScene();
    checkPause();
}
