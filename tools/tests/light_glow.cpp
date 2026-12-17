#include "effect_render.h"
#include "screen.h"
#include "stage.h"
#include "stage_lights.h"
#include "view.h"
#include <cassert>

ApiVector4 *apiScale4(ApiVector4 *out, const ApiVector4 *in, float scale)
{
    *out = ApiVector4(in->x * scale, in->y * scale, in->z * scale, in->w * scale);
    return out;
}

static const EffectWord *glow(int view)
{
    return EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[0];
}

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
}

void checkLightGlow()
{
    auto stage = currentStage;
    auto flags = gameFlags;
    auto *savedMap = areaMaps[1];
    auto *savedPlayer = playerActors[0];
    auto *savedFirst = primaryCamera, *savedSecond = secondaryCamera;
    auto view = firstViewMatrix, projection = firstProjection;
    auto view2 = secondViewMatrix, projection2 = secondProjection;
    struct {
        AreaMap map;
        signed char area;
    } tile = {{20000, 10000, -20000, 20000, 1, 0, 0, 0, {sizeof(AreaMap)}}, 2};
    areaMaps[1] = &tile.map;
    Actor player = {};
    playerActors[0] = &player;
    Camera first = {}, second = {};
    primaryCamera = &first;
    secondaryCamera = &second;
    firstViewMatrix = identity;
    firstViewMatrix.rows[3].z = 12000;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00005f;
    secondViewMatrix = firstViewMatrix;
    secondProjection = firstProjection;

    currentStage = 0;
    assert(!startStageLights() && taskCount == 2);
    currentStage = 16;
    gameFlags = 0;
    auto *lights = startStageLights();
    assert(lights->group == 17 && lights->radius == 170 && lights->alternate == updateStageLights);
    first.target = first.eye = second.eye = stageLightSites[4];
    first.eye.x -= 100;
    second.eye.x += 100;
    tick();
    assert(effectCount[0] == 1 && !effectCount[1] && lights->alpha[0] == 27);
    assert(glow(0)[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    assert(glow(0)[25].bits == 0x1be0bc44 && glow(0)[26].scalar == 0.5f / 256);
    assert(glow(0)[27].scalar == 128.5f / 256 && glow(0)[22].scalar == -170);
    tile.area = 5;
    gameFlags = SplitScreen;
    tick(1);
    assert(effectCount[0] == 1 && effectCount[1] == 1 && lights->frame == 2);
    assert(glow(0)[18].scalar < first.target.x - 59 && glow(1)[18].scalar > first.target.x + 59);
    tick();
    tick();
    assert(lights->frame == 4 && lights->alpha[0] == 24);
    for (int i = 0; i < 4; ++i)
        tick(1);
    assert(!lights->frame && lights->alpha[0] == 27);
    first.eye.y += 101;
    tick();
    assert(!effectCount[0] && !effectCount[1]);
    first.eye.y -= 101;
    first.target.z -= 2000;
    tick();
    assert(!effectCount[0] && !lights->alpha[0]);

    gameFlags = 0;
    tile.area = 1;
    first.eye = first.target = stageLightSites[0];
    first.eye.x -= 100;
    tick();
    assert(effectCount[0] == 4);
    tile.area = 3;
    first.eye = first.target = stageLightSites[13];
    first.eye.x += 100;
    player.stagePosition = {11931, -401, -6251, 1};
    tick();
    assert(!effectCount[0]);
    player.stagePosition.x = 11930;
    tick();
    assert(effectCount[0] && lights->alpha[8]);
    stageSignals = EndStage;
    tick(1);
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
    currentStage = stage;
    gameFlags = flags;
    firstViewMatrix = view;
    firstProjection = projection;
    secondViewMatrix = view2;
    secondProjection = projection2;
    playerActors[0] = savedPlayer;
    primaryCamera = savedFirst;
    secondaryCamera = savedSecond;
    areaMaps[1] = savedMap;
}
