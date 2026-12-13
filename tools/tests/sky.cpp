#include "sky_mesh.h"
#include "stage.h"
#include "stage_resources.h"
#include "view.h"
#include <cassert>
#include <cmath>

Vec4 skyBounds[2];
void buildSkyAlternative() { assert(false); }

static bool close(float a, double b)
{
    return std::abs(a - b) < 0.0002;
}

static void grid(const SkyPreset &preset)
{
    assert(skyFaceCount == 364 && skyReady && skyPointCount > 0 && skyPointCount <= SkyVertexCapacity);
    int face = 0;
    for (int z = 0; z < 8; ++z) {
        for (int x = 0; x < 8; ++x) {
            int edge = x < 4 ? x : 7 - x;
            if (z < edge)
                edge = z;
            if (7 - z < edge)
                edge = 7 - z;
            int n = edge == 0 ? 1 : edge == 1 ? 2 : 4;
            assert(skySubdivisions(x, z) == n);
            double eighth = std::acos(-1.0) / 8;
            for (int row = 0; row < n; ++row) {
                for (int col = 0; col < n; ++col, ++face) {
                    for (int j = 0; j < 4; ++j) {
                        auto &v = skyVertices[4*face + j];
                        int id = skyIndices[4*face + (j < 2 ? j : 5 - j)];
                        assert(id >= 0 && id < skyPointCount);
                        assert(v.x == skyPoints[id].x && v.y == -skyPoints[id].y && v.z == skyPoints[id].z);
                        double u = double(col + (j == 1 || j == 2)) / n;
                        double t = double(row + (j >= 2)) / n;
                        auto mix = [=](auto f, int i, double s) {
                            return f(i*eighth)*(1-s) + f((i+1)*eighth)*s;
                        };
                        assert(close(v.x, -400*mix(cos, x, u)));
                        assert(close(v.z, -400*mix(cos, z, t)));
                        assert(close(v.y, 88*mix(sin, x, u)*mix(sin, z, t)));
                        assert(v.u == (x*preset.repeatU % 8 + u*preset.repeatU) / 8);
                        assert(v.v == (z*preset.repeatV % 8 + t*preset.repeatV) / 8);
                        if (!x && !z && !col && !row && !j)
                            assert(v.color == toARGB(preset.outerColor));
                        if (x == 4 && z == 4 && !col && !row && !j)
                            assert(v.color == toARGB(preset.innerColor));
                    }
                }
            }
        }
    }
    assert(face == skyFaceCount);
}

static void rings(const SkyPreset &preset)
{
    assert(skyReady && skyFaceCount == 160 && skyPointCount == 181);
    assert(skyBandCount == 160 && skyCapCount == 20);
    auto same = [](const TexturedPoint &a, const TexturedPoint &b) {
        assert(a.x == b.x && a.y == b.y && a.z == b.z);
    };
    for (int col = 0; col < 20; ++col) {
        int adjacent = (col + 1) % 20;
        for (int row = 0; row < 8; ++row) {
            auto p = skyVertices + (row*20 + col)*4;
            auto next = skyVertices + (row*20 + adjacent)*4;
            same(p[1], next[0]);
            same(p[2], next[3]);
            assert(p[0].y > p[3].y && p[0].v < p[3].v && p[0].u < p[1].u);
            if (row < 7)
                same(p[0], p[83]);
            else
                same(p[0], skyVertices[641 + col*3]);
        }
        auto cap = skyVertices + 640 + col*3;
        same(cap[2], skyVertices[641 + adjacent*3]);
        assert(!cap[0].x && !cap[0].z && cap[0].y == 400);
        assert(cap[0].color == toARGB(preset.innerColor));
    }
}

void checkSky()
{
    initTasks();
    stageSignals = 0;
    for (int i = 0; i < 39; ++i) {
        startSkyPreset(i);
        assert(skyDome && skyIndex == i && skyDome->group == 17 && skyDome->priority == 50);
        auto &p = skyPresets[i];
        if (p.flags & 0x40)
            rings(p);
        else
            grid(p);
        skyDome->degrees = 359;
        skyDome->ticks = 60000;
        skyDome->offset = skyDome->secondOffset = 1;
        runTasks(0);
        assert(!skyDome->degrees && !skyDome->ticks);
        assert(skyOffset == (1 + p.scroll) - (p.scroll > 0));
        assert(secondSkyOffset == (1 + p.secondScroll) - (p.secondScroll > 0));
        runTasks(1);
        assert(!skyDome->ticks);
        stopSky();
        runTasks(0);
        assert(!skyDome && !skyReady && taskCount == 2);
    }
    int skies = 0, landscapes = 0;
    for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
        for (currentStage = 0; currentStage < 31; ++currentStage) {
            stageSignals = 0;
            startSky();
            startLandscape();
            startSkyPreset(5);
            assert(taskCount == 4 && landscapeActive);
            assert(skyIndex == stageSkies[stageLayout][currentStage][0]);
            assert(landscapeIndex == stageLandscapes[stageLayout][currentStage][0]);
            for (int i = 0; i < 4; ++i) {
                selectSky(i);
                assert(skyVariant == i && skyIndex == stageSkies[stageLayout][currentStage][i]);
                assert(landscapeIndex == stageLandscapes[stageLayout][currentStage][i]);
                int ticks = skyDome->ticks;
                runTasks(0);
                assert(skyDome->ticks == ticks + (skyIndex >= 0));
                skies += skyIndex >= 0;
                landscapes += landscapeIndex >= 0;
            }
            stageSignals = EndStage;
            runTasks(1);
            assert(!landscapeActive);
            stopSky();
            runTasks(0);
            assert(!skyVariant && taskCount == 2);
        }
    }
    assert(skies == 69 && landscapes == 41);
    currentStage = 0;
    stageLayout = 3;
    startSky();
    assert(skyIndex == 2);
    stopSky();
    runTasks(0);
    for (auto &r : stage4SkyRegions) {
        primaryCamera->eye = {r.x, 20000, r.z, 1};
        assert(skyVisibility(4, 1) == 0x300);
    }
    primaryCamera->eye = {12230, 0, -6800, 1};
    assert(!skyVisibility(4, 1) && skyVisibility(3, 0) == 1);
    primaryCamera->eye.x -= 1;
    assert(skyVisibility(4, 0) == 1);
    setGameplaySuspension(1);
    assert(!skyVisibility(3, 0));
    setGameplaySuspension(0);
}
