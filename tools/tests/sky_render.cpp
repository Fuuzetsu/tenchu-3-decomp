// Check the geometry and state at each device call. No device is required.
#include "draw_queue.h"
#include "effect_queue.h"
#include "sky_render.h"
#include "stage.h"
#include "stage_moon.h"
#include "stage_resources.h"
#include <cassert>
#include <cmath>
#include <initializer_list>

DrawQueue drawQueue;
unsigned demoFlags;
static unsigned stages[32], states[160], format;
static int viewport, connected, faces, caps, stars, moons, panels, restores, slot;
static Matrix4 world, savedProjection;
static float leftEdge, topEdge;
static float scroll, halfWidth;
static Camera other;
static Camera *camera;

DrawQueue::DrawQueue() {}
void DrawQueue::bindBase(int texture) { slot = texture; }
int isSessionConnected() { return connected; }

void drawBillboard(int view)
{
    assert(view == viewport && states[ShadeMode] == Flat);
    ++moons;
}

ApiMatrix *apiRotateY(ApiMatrix *out, float angle)
{
    apiIdentity(out);
    out->rows[0].x = out->rows[2].z = std::cos(angle);
    out->rows[0].z = -std::sin(angle);
    out->rows[2].x = std::sin(angle);
    return out;
}

ApiMatrix *apiPerspectiveOffCenter(ApiMatrix *out, float left, float right, float bottom, float top,
                                   float nearValue, float farValue)
{
    assert(left == -right && bottom == -top && top == 240);
    assert(nearValue == 500 && farValue == 5000);
    halfWidth = right;
    return apiIdentity(out);
}

int SetTransform(TransformSlot which, const Matrix4 *matrix)
{
    if (which == TextureSlot0)
        scroll = matrix->rows[2].x;
    else if (which == WorldSlot)
        world = *matrix;
    else {
        assert(which == ProjectionSlot);
        if (matrix != &skyProjection[viewport]) {
            for (int r = 0; r < 4; ++r)
                for (int c = 0; c < 4; ++c)
                    assert(matrix->elements[r][c] == savedProjection.elements[r][c]);
            ++restores;
        }
    }
    return 0;
}

int GetStageState(unsigned stage, StageState key, unsigned *value)
{
    assert(!stage);
    *value = stages[key];
    return 0;
}

int SetStageState(unsigned stage, StageState key, unsigned value)
{
    assert(!stage);
    stages[key] = value;
    return 0;
}

int SetRenderState(RenderState key, unsigned value)
{
    states[key] = value;
    return 0;
}

int SetVertexShader(unsigned value)
{
    format = value;
    return 0;
}

int DrawPrimitiveUP(unsigned type, unsigned count, const void *data, unsigned stride)
{
    assert(!states[DepthWriteEnable] && !states[DepthEnable]);
    if (type == QuadList) {
        const auto &p = skyPresets[skyIndex];
        assert(format == WorldTextureFormat && stride == sizeof(TexturedPoint));
        assert(data == skyVertices && count == (p.flags & 64 ? 160 : 364));
        assert(stages[TextureTransformFlags] == 2);
        assert(states[CullMode] == (p.flags & 64 ? unsigned(CullClockwise) : unsigned(CullCounterClockwise)));
        assert(scroll == (p.secondScroll && faces % 2 ? secondSkyOffset : skyOffset));
        assert(slot == skyTextures[viewport] && world.rows[3].x == camera->eye.x);
        bool flipped = faces >= (p.secondScroll ? 2 : 1);
        assert(world.rows[1].y == (flipped ? -1 : 1));
        float y = flipped ? (p.alternateHeight ? p.alternateHeight : -p.height) : p.height;
        assert(world.rows[3].y == -(camera->eye.y + y));
        ++faces;
    } else if (type == TriangleList) {
        assert(count == 20 && data == skyVertices + 640);
        assert(states[CullMode] == CullCounterClockwise);
        ++caps;
    } else if (format == TextureFormat) {
        auto v = (const TextureVertex *)data;
        const auto &p = landscapePresets[landscapeIndex];
        assert(count == 2 && type == TriangleStrip && stride == sizeof(TextureVertex));
        assert(slot == (p.alternateTexture ? 234 : 11));
        assert(v[0].x <= 640 && v[1].x >= 0 && v[1].x - v[0].x == p.width);
        assert(v[2].y - v[0].y == p.height * 2);
        assert(v[0].u == 0.5f/256 && v[3].u == 255.5f/256 && v[3].v > v[0].v);
        assert(v[0].color == toARGB(p.color));
        if (!panels || leftEdge > v[0].x)
            leftEdge = v[0].x;
        topEdge = v[0].y;
        ++panels;
    } else {
        auto v = (const TexturedPoint *)data;
        assert(count == 2 && type == TriangleStrip && stride == sizeof(TexturedPoint));
        assert(stars < 32 && slot == 2 && states[ShadeMode] == Flat);
        auto &star = skyStars[stars++];
        assert(world.rows[3].x == camera->eye.x + star.x && world.rows[3].y == -(camera->eye.y + star.y));
        assert(v[3].x == star.w * 2 && v[3].y == v[3].x && v[0].color == 0xff408080);
        assert(effectViewIndex == (viewport == 2));
    }
    return 0;
}

static void checkFrame()
{
    faces = caps = stars = moons = panels = restores = 0;
    for (int i = 0; i < 32; ++i)
        stages[i] = 100 + i;
    GetTransform(ProjectionSlot, &savedProjection);
    drawSky(viewport);
    for (int i : {AlphaOp, AlphaArg1, AlphaArg2, ColorOp, ColorArg1, ColorArg2})
        assert(stages[i] == 100u + i);
    assert(states[DepthWriteEnable] && states[DepthEnable] && states[ShadeMode] == Gouraud);
    assert(restores == stars + panels + faces);
}

void checkSkyDraws()
{
    currentStage = stageSignals = stageLayout = 0;
    secondaryCamera = &other;
    primaryCamera->eye = {100, 20, 30, 1};
    other.eye = {200, 40, 60, 1};
    firstViewMatrix = secondViewMatrix = identity;
    for (viewport = 0; viewport < 3; ++viewport) {
        camera = viewport == 2 ? secondaryCamera : primaryCamera;
        camera->target = camera->eye;
        camera->target.z += 50;
        auto &view = viewports[viewport];
        view.nearPlane = 500;
        view.farPlane = 5000;
        view.centerX = viewport == 0 ? 2048 : viewport == 1 ? 1888 : 2208;
        view.centerY = 2048;
        for (int i = 0; i < 39; ++i) {
            startSkyPreset(i);
            runTasks(0);
            auto &p = skyPresets[i];
            moonActive = i % 2;
            for (connected = 0; connected < 2; ++connected) {
                checkFrame();
                assert(faces == (p.flags & 4 ? 2 : 1) * (p.secondScroll ? 2 : 1));
                assert(caps == (p.flags & 64 ? faces : 0));
                assert(stars == (p.flags & 2 ? 32 : 0) && moons == moonActive);
                assert(!panels && skyTextures[viewport] == 10 && !stages[TextureTransformFlags]);
                assert(halfWidth == (!viewport || connected ? 320 : 160));
            }
            stopSky();
            runTasks(0);
        }
        startSkyPreset(35);
        skyVariant = 1;
        stageLayout = 2;
        checkFrame();
        assert(skyTextures[viewport] == 15);
        stageLayout = 0;
        checkFrame();
        assert(skyTextures[viewport] == 134);
        skyVariant = 2;
        checkFrame();
        assert(skyTextures[viewport] == 135);
        stopSky();
        runTasks(0);
        landscapeActive = 1;
        moonActive = 0;
        for (landscapeIndex = 0; landscapeIndex < 36; ++landscapeIndex) {
            checkFrame();
            assert(!faces && panels >= 1);
        }
        landscapeIndex = 2;
        camera->target = camera->eye;
        camera->target.x += 50;
        checkFrame();
        assert(panels == 2 && leftEdge == -160 && topEdge == 174);
        camera->target.x -= 100;
        checkFrame();
        assert(panels == 2 && leftEdge == -480 && topEdge == 174);
        camera->target.y += 50;
        checkFrame();
        assert(panels == 2 && leftEdge == -480 && std::abs(topEdge + 226) < 0.001f);
        demoFlags = 1;
        panels = 0;
        drawSky(viewport);
        assert(!panels);
        demoFlags = landscapeActive = 0;
    }
    secondaryCamera = nullptr;
}
