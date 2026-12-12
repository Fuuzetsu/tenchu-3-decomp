#include "area_lights.h"
#include "area_loading.h"
#include "body_list.h"
#include "camera_control.h"
#include "draw_packets.h"
#include "enemy.h"
#include "flame_effects.h"
#include "screen.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_maps.h"
#include "stage_moon.h"
#include <algorithm>
#include <cassert>
#include <vector>

ApiVector3 *apiNormalize3(ApiVector3 *out, const ApiVector3 *in)
{
    assert(!in->x && !in->y && in->z > 0);
    *out = ApiVector3(0, 0, 1);
    return out;
}

static Camera camera;
Camera *primaryCamera = &camera, *secondaryCamera;
ViewState primaryView;
StageMesh::StageMesh() {}
StageMesh::~StageMesh() {}
StageMesh areaMeshes[8], *areaDrawMeshes[8];
StageDrawNode areaDrawNodes[8];
int stageLoadStep;
int (*stageFallZone)(const Vec4 *, int);
int (*selectEnemyLayer)(const Vec4 *, int);
unsigned (*stageActorResponse)(Actor *, Vec4 *, float *);
HeightMap *(*findHeightMap)(Vec4 *);
HeightMap *firstHeightMap(Vec4 *) { return nullptr; }
static int draws, names, moonDraws;
void setAreaMeshNames() { ++names; }
int loadInitialAreas() { return ++stageLoadStep == 202; }
int submitModelNode(ModelDrawNode *node, int mode)
{
    assert(node == areaDrawNodes && !mode);
    ++draws;
    return 1;
}

void setBillboard(const Vec4 *position, const TexturedPoint *v)
{
    assert(position->x == -3600 && position->y == -4200 && position->z == 3000 && position->w == 1);
    assert(v[0].x == -200 && v[3].y == 200 && v[3].color == 0xff808080);
    ++moonDraws;
}

#define START(i) int startStage##i() { return 100 + i; }
START(0) START(1) START(2) START(3) START(4) START(5) START(6) START(7)
START(8) START(9) START(17) START(18) START(26) START(29) START(30)
#undef START

// Check every group combination from the stage tables. Use a view box
// containing every source so that even distant ties enter the comparison.
template <int N, int M>
static int checkSets(AreaLightSet (&sets)[N], AreaLightGroup (&groups)[M])
{
    Vec4 focus = {42, 9, -33, 1};
    for (auto &set : sets) {
        areaLights.count = 0;
        std::vector<float> distances;
        assert(set.count >= 0 && set.count <= 4);
        for (int i = 0; i < set.count; ++i) {
            assert(set.groups[i] < M);
            auto &group = groups[set.groups[i]];
            for (int j = 0; j < group.count; ++j) {
                auto &p = group.presets[j];
                float x = p.x - focus.x, z = p.z - focus.z;
                distances.push_back(x*x + z*z);
            }
            selectAreaLights(&areaLights, &focus, &group);
        }
        std::sort(distances.begin(), distances.end());
        if (distances.size() > AreaLightLimit)
            distances.resize(AreaLightLimit);
        std::vector<float> found;
        for (int i = 0; i < areaLights.count; ++i)
            found.push_back(areaLights.entries[i].distance);
        std::sort(found.begin(), found.end());
        assert(found == distances);
        applyAreaLights();
        assert(!lights[FirstAreaLight + areaLights.count].enabled);
        assert(flameContacts.count <= flames[0].count + flames[1].count);
    }
    return N;
}

static void selectLights()
{
    resetLights();
    Vec4 focus = {};
    LightPreset test[24] = {};
    for (auto &p : test)
        p.enabled = 1;
    test[0].z = 400;
    test[0].y = -10000;
    test[1].z = 401;
    test[2].z = -401;
    AreaLightGroup group = {3, test};
    clearViewBoxes();
    selectAreaLights(&areaLights, &focus, &group);
    assert(areaLights.count == 1 && areaLights.entries[0].preset == test);
    areaLights.count = 0;
    camera.target.z = 1;
    buildViewBoxes(500, 1);
    selectAreaLights(&areaLights, &focus, &group);
    assert(areaLights.count == 2 && areaLights.entries[1].preset == test + 1);

    areaLights.count = 0;
    group.count = 24;
    for (int i = 0; i < 24; ++i)
        test[i].z = 10;
    test[5].z = 11;
    test[23].z = 9;
    selectAreaLights(&areaLights, &focus, &group);
    assert(areaLights.count == 21);
    assert(areaLights.entries[0].preset == test + 23 && areaLights.entries[5].preset == test + 21);

    areaLights.count = 0;
    group.count = 6;
    test[0].flags = 0x9000;
    test[0].mode = 2;
    test[1].flags = test[2].flags = 0x8000;
    test[3].flags = 0x800;
    test[4].flags = 0x400;
    test[5].flags = 0x4000;
    stage4GroupCount = 1;
    stage4Groups[0].mask = 2;
    flames[0].capacity = candles.capacity = 1;
    flames[1].capacity = 2;
    selectAreaLights(&areaLights, &focus, &group);
    lights[9].enabled = lights[25].enabled = 1;
    applyAreaLights();
    assert(flames[0].count == 1 && flameLights[0][0] == 4);
    assert(flames[1].count == 2 && flameLights[1][0] == 6 && flameLights[1][1] == 7);
    assert(flameContacts.count == 2 && candles.count == 1 && candles.positions[0].z == 11);
    assert(lights[8].enabled && !lights[9].enabled && !lights[25].enabled);
    stage4GroupCount = 0;
    flames[0].capacity = flames[1].capacity = candles.capacity = 32;
    camera.eye.z = -60000;
    buildViewBoxes(120000, 1);
    assert(stage5LightGroups[1].presets + 29 == stage5LightGroups[2].presets);
    assert(stage16LightGroup.presets == stage0LightGroups[0].presets);
    int total = 0;
#define CHECK(s) total += checkSets(stage##s##LightSets, stage##s##LightGroups)
    CHECK(0); CHECK(1); CHECK(2); CHECK(3); CHECK(4); CHECK(5); CHECK(6);
    CHECK(7); CHECK(8); CHECK(9); CHECK(17); CHECK(29); CHECK(30);
#undef CHECK
    assert(total == 161);
}

void checkStageLights()
{
    gameFlags = stageSignals = 0;
    selectLights();
    for (int i = 0; i <= 30; ++i) {
        if ((i >= 10 && i <= 15) || (i >= 20 && i <= 25))
            continue;
        int expected = i == 19 || i == 27 ? 0 : i == 16 || i == 28 ? 100 : 100 + i;
        assert(startStageScene(i) == expected);
    }
    assert(!startStageScene(-1) && !startStageScene(31));
    initBodyLists();
    for (int i = 10; i <= 15; ++i) {
        for (int slot : {i, i + 10}) {
            int (*load)() = i == 10 ? initStage10 : i == 12 ? initStage12 : initStage11;
            names = draws = moonDraws = 0;
            stageLoadStep = 200;
            stageSignals = 0;
            assert(!load() && load() && names == 1);
            assert(startStageScene(slot) == 1);
            assert(updateStageArea == (i == 12 ? drawStage12 : drawSingleArea));
            assert(findHeightMap == firstHeightMap && !stageFallZone && !selectEnemyLayer);
            areaDrawMeshes[0] = 0;
            updateStageArea(nullptr);
            assert(!draws);
            for (auto &mesh : areaMeshes)
                mesh.drawn = 1;
            areaDrawMeshes[0] = areaMeshes;
            updateStageArea(nullptr);
            assert(draws == 1);
            for (auto &mesh : areaMeshes)
                assert(!mesh.drawn);
            if (i == 12) {
                assert(candles.count == 6 && flames[0].count == 15 && actorBodyCount == 1);
                for (int k = 0; k < 15; ++k) {
                    const auto &p = flames[0].positions[k], &q = lights[10 + k].position;
                    assert(flameLights[0][k] == k + 10 && p.x == q.x && p.z == q.z && p.y == q.y + 20);
                }
            } else if (i == 10)
                assert(candles.count == 3 && candles.positions[2].x == 642);
            else if (i == 13) {
                assert(moonActive && taskHead->next->update == updateStage13Moon);
                runTasks(0);
                assert(moonDraws == 1);
            }
            stageSignals = EndStage;
            runTasks(0);
            runTasks(0);
            assert(taskCount == 2 && !actorBodyCount && !moonActive);
        }
    }
    releaseBodyLists();
}
