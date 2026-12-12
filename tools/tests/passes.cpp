// Trace individual draw passes with a synthetic mesh and translation-only view.
#include "controller.h"
#include "model_pool.h"
#include "model_render.h"
#include "screen_capture.h"
#include "screen.h"
#include "test_view.h"
#include <cmath>
#include <cstring>
#include <vector>

Light lights[LightCount];
int dynamicLightCount, onlineEnabled, sessionConnected, sessionHost;
unsigned demoFlags;
int modelHighlight, highlightLevel;
extern "C" int _stricmp(const char *a, const char *b) { return strcasecmp(a, b); }
static std::vector<int> views;
void setModelViewport(int view) { views.push_back(view); }
int Model::releaseAttachments() { return 0; }

ApiQuaternion::ApiQuaternion() {}
ApiVector4::ApiVector4(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
ApiVector3 &ApiVector3::operator+=(const ApiVector3 &v)
{
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
}
ApiVector3 &ApiVector3::operator-=(const ApiVector3 &v)
{
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
}
ApiVector3 ApiVector3::operator-(const ApiVector3 &v) const { return {x-v.x, y-v.y, z-v.z}; }
ApiVector3 &ApiVector3::operator*=(float f)
{
    x *= f;
    y *= f;
    z *= f;
    return *this;
}
float apiDot3(const ApiVector3 *a, const ApiVector3 *b)
{
    return a->x*b->x + a->y*b->y + a->z*b->z;
}
ApiVector3 *apiCross3(ApiVector3 *out, const ApiVector3 *a, const ApiVector3 *b)
{
    *out = ApiVector3(a->y*b->z - a->z*b->y, a->z*b->x - a->x*b->z, a->x*b->y - a->y*b->x);
    return out;
}
ApiVector3 *apiNormalize3(ApiVector3 *out, const ApiVector3 *v)
{
    float length = apiLength3(v);
    *out = *v * (length ? 1.0f / length : 0.0f);
    return out;
}
ApiVector3 &ApiVector3::operator/=(float d)
{
    x /= d;
    y /= d;
    z /= d;
    return *this;
}
ApiVector3 ApiVector3::operator*(float f) const { return {x*f, y*f, z*f}; }
float apiLength3(const ApiVector3 *v) { return std::sqrt(v->x*v->x + v->y*v->y + v->z*v->z); }
ApiMatrix *apiIdentity(ApiMatrix *out)
{
    static_cast<Matrix4 &>(*out) = identity;
    return out;
}
ApiMatrix *apiTranspose(ApiMatrix *out, const ApiMatrix *in)
{
    ApiMatrix copy = *in;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            out->elements[i][j] = copy.elements[j][i];
    return out;
}

struct Pass {
    unsigned shader, write, depth, blend, src, dest, cull, stencil, alpha, address;
    Texture *texture;
    void *source, *target;
};
struct Endpoint { float x, y, z; unsigned color; };
struct Line { Endpoint start, end; };
static std::vector<Pass> passes;
static std::vector<Line> lines;
static unsigned states[160], stages[32], shader;
static Texture *texture;
static void *streams[3];
static Vec4 constants[96];

int SetRenderState(RenderState state, unsigned value) { states[state] = value; return 0; }
int GetRenderState(RenderState state, unsigned *value) { *value = states[state]; return 0; }
int SetStageState(unsigned stage, StageState state, unsigned value)
{
    assert(stage == 0);
    stages[state] = value;
    return 0;
}
int SetTexture(unsigned stage, Texture *t) { assert(!stage); texture = t; return 0; }
int SetIndices(void *, unsigned base) { assert(!base); return 0; }
int SetStreamSource(unsigned stream, void *buffer, unsigned stride)
{
    assert(stream < 3 && stride == (stream == 1 ? 20 : vertexColorShader && shader == vertexColorShader ? 24 : 32));
    streams[stream] = buffer;
    return 0;
}
int SetTransform(TransformSlot slot, const Matrix4 *) { assert(slot == WorldSlot); return 0; }
int SetPixelShader(unsigned program) { assert(!program); return 0; }
int SetVertexShader(unsigned program) { shader = program; return 0; }
int SetVertexShaderConstant(int start, const void *values, unsigned count)
{
    assert(start >= 0 && start + count <= 96);
    std::memcpy(constants + start, values, count * sizeof(Vec4));
    return 0;
}
int DrawIndexedPrimitive(unsigned type, unsigned, unsigned count, unsigned, unsigned primitives)
{
    assert(type == TriangleStrip && primitives == 2 && count == 4);
    passes.push_back({shader, states[ColorWriteEnable], states[DepthWriteEnable],
                      states[AlphaBlendEnable], states[SourceBlend], states[DestinationBlend],
                      states[CullMode], states[StencilPass], states[AlphaReference],
                      stages[AddressU], texture, streams[0], streams[2]});
    return 0;
}
struct ClothPass {
    unsigned cull, firstColor;
    Texture *texture;
    ClothVertex first, last;
};
static std::vector<ClothPass> clothPasses;
int DrawIndexedPrimitiveUP(unsigned type, unsigned min, unsigned count, unsigned primitives,
                           const void *indices, unsigned format, const void *vertices, unsigned stride)
{
    assert(type == TriangleList && !min && format == Index16 && stride == sizeof(ClothVertex));
    assert(shader == WorldTextureFormat && states[DepthEnable] && states[DepthWriteEnable]);
    auto *points = static_cast<const ClothVertex *>(vertices);
    for (unsigned i = 0; i < primitives * 3; ++i)
        assert(static_cast<const unsigned short *>(indices)[i] < count);
    if (texture == captureTexture) {
        assert(!states[AlphaBlendEnable] && !states[AlphaTestEnable] && stages[AddressU] == Clamp);
    } else {
        assert(states[AlphaBlendEnable] && states[AlphaTestEnable]);
    }
    clothPasses.push_back({states[CullMode], points[0].color, texture, points[0], points[count-1]});
    return 0;
}
int DrawPrimitiveUP(unsigned type, unsigned count, const void *vertices, unsigned stride)
{
    assert(type == LineList && count == 2 && stride == sizeof(Endpoint));
    assert(!states[DepthEnable] && shader == WorldColorFormat && !texture);
    Line line;
    std::memcpy(&line, vertices, sizeof(line));
    lines.push_back(line);
    return 0;
}

static void guestCloth(Model &mesh)
{
    for (int bank = 0; bank <= 10; ++bank) {
        mesh.bankId = bank;
        for (int clip = 40; clip <= 68; ++clip) {
            mesh.motionIndex = clip - 2;
            for (int frame : {53, 54}) {
                mesh.frame = frame;
                sessionConnected = onlineEnabled = 1;
                bool active = (bank == 2 && ((clip == 59 && frame == 54) || (clip >= 63 && clip <= 65))) ||
                              (bank == 6 && ((clip == 46 && frame == 54) || (clip >= 43 && clip <= 45))) ||
                              ((bank == 8 || bank == 9) && clip >= 64 && clip <= (frame == 53 ? 66 : 67));
                mesh.updateGuestCloth();
                assert(mesh.clothEnabled == active && (activeCloth[0].owner == &mesh) == active);
            }
        }
    }
    mesh.setCloth(1);
    sessionHost = 1;
    mesh.updateGuestCloth();
    sessionConnected = sessionHost = 0;
    mesh.updateGuestCloth();
    assert(mesh.clothEnabled);
    mesh.setCloth(0);
}

static void checkLights(Model &model)
{
    actorLights.radiusScale = 2;
    actorLights.lightScale = 2;
    actorLights.specular = 0.05f;
    actorLights.ambient = {0.5f, 0.25f, 0.1f, 1};
    for (int i = 0; i < 3; ++i) {
        actorLights.nearest[i] = i;
        lights[i].position = {10, -20, 100, 1};
        lights[i].radius = 5;
    }
    lights[0].color.x = 0.5f;
    lights[1].color.y = 1;
    lights[1].position.y = -25;
    lights[2].color.z = 0.5f;
    for (int mode = 1; mode <= 6; ++mode) {
        ModelLights local = actorLights;
        gameMode = mode;
        transformModelLights(&local, &model.world);
        assert(local.positions[1].y == 5 && local.positions[1].w == 10);
        assert(local.ambient.x == 0.475f && local.ambient.y == 0.2375f);
        if (mode == 2 || mode == InMission || mode == SkillDemonstration) {
            assert(local.colors[2].z == 0.4f && local.positions[2].w == 1000000);
            assert(local.ambient.z == 0.1f);
        } else {
            assert(local.colors[2].z == 1 && local.positions[2].w == 10);
            assert(std::abs(local.ambient.z - 0.055f) < 1e-6f);
        }
    }
    uploadLegacyLights(nullptr, &actorLights, &model.world);
    assert(constants[6].z == -100 && constants[6].w == 0.05f);
    areaLightCount = dynamicLightCount = 2;
    lights[FirstAreaLight].position = {5, -20, 100, 1};
    lights[FirstAreaLight].radius = 5;
    lights[FirstDynamicLight].position = {10, -20, 105, 1};
    lights[FirstDynamicLight].radius = 10;
    setShadowDirection(&actorLights, &model.world);
    assert(shadowDirection.x == 0.5f && shadowDirection.y == -0.75f && shadowDirection.z == -0.75f);
}

static void checkLegacy()
{
    LegacyModel instance;
    legacyShader = 7;
    highlightShader = 8;
    vertexColorShader = 9;
    legacyLights = actorLights;
    legacyLights.colors[0].x = 0.75f;
    instance.mode = LegacyColors;
    instance.stride = 24;
    instance.draw();
    assert(shader == vertexColorShader && constants[17].x == 0.75f && !states[LightingEnable]);
    assert(states[ColorVertexEnable] && !states[CullMode]);
    instance.mode = LegacyNormals;
    instance.stride = 32;
    instance.draw();
    assert(shader == legacyShader && !states[ColorVertexEnable] && states[LightingEnable]);
    assert(constants[6].w == legacyLights.specular && constants[7].x == actorLights.colors[0].x);
    instance.mode = LegacyHighlight;
    instance.draw();
    assert(shader == legacyShader);
    modelHighlight = 1;
    highlightLevel = 192;
    instance.draw();
    assert(shader == highlightShader && constants[17].x == 0.75f && constants[17].w == 0);
}

static void checkCloth()
{
    // A triangle with a pinned vertex and one edge stretched two units.
    ModelAttachment part;
    part.vertexCount = part.indexCount = 3;
    part.indices[1] = 1;
    part.indices[2] = 2;
    part.mesh[1].x = 2;
    part.mesh[2].y = 2;
    part.vertices[0].pinned = 1;
    part.init(&part);
    part.mesh[1].x = 4;
    part.vertices[0].neighbors[1] = part.vertices[1].neighbors[1] = 0xffff;
    part.vertices[2].neighbors[0] = part.vertices[2].neighbors[1] = 0xffff;
    part.applyTension();
    assert(part.vertices[1].velocityOrPin.x == -1 && part.pinCount == 1);
    assert(part.vertices[0].velocityOrPin.x == 0 && part.vertices[1].visited);
    part.setFloor(-5);
    part.integrate();
    assert(part.mesh[1].x == 3 && !part.vertices[1].visited);
    part.setFloor(10);
    part.integrate();
    assert(part.mesh[1].y == 11 && part.mesh[0].y == 0);
    part.mesh[1].y = 0;
    part.mesh[2].y = 2;
    part.vertices[1].velocityOrPin.x = 0;
    part.pinCount = 0;
    part.buildLinks();
    part.updateNormals();
    assert(part.vertices[0].normal.z == -1);

    Model actor;
    actor.attachmentCount = 1;
    actor.attachments[0] = &part;
    apiIdentity(&actor.palette[0]);
    apiIdentity(&actor.world);
    actor.world.rows[3].x = 10;
    actor.world.rows[3].y = 20;
    actor.floorHeight = 0;
    actor.updateAttachments();
    assert(part.gravity == 1.5f && part.damping == 0.7f && part.floorY == -20);
    assert(part.mesh[0].y == 0 && part.mesh[1].y == -1.05f && part.mesh[2].y == 2.0f - 1.05f);
    assert(part.transform.rows[3].x == 10 && part.movement.x == 0);
    actor.palette[0].rows[3].x = 5;
    part.movePins(&actor.palette[0]);
    assert(part.mesh[0].x == 5 && part.movement.x == 5);
    actor.world.rows[3].x = 35;
    part.moveWorld(&actor.world);
    assert(part.movement.x == 30);
    actor.world.rows[3].x = 36;
    part.moveWorld(&actor.world);
    assert(part.movement.x == 0);
    actor.palette[0].rows[3].x = 106;
    part.movePins(&actor.palette[0]);
    assert(part.mesh[0].x == 106 && part.mesh[1].x == 2 - 101);

    ModelAttachment grid;
    grid.makeGrid(2, 2, 3, 4);
    grid.mesh[2].y = -6;
    grid.constrainGrid();
    assert(grid.mesh[2].y == -4 && grid.pinCount == 2);
    grid.softPins = 1;
    grid.mesh[2].y = -6;
    grid.constrainGrid();
    assert(grid.mesh[2].y == -6 && grid.vertices[2].velocityOrPin.y > 0.5f);

    ModelGroup group = {};
    actor.groups = &group;
    group.materialCount = actor.groupCount = 1;
    std::strcpy(group.materials[0].name, "Cloth");
    group.textures[0][0] = reinterpret_cast<Texture *>(&group);
    part.mesh[0].x = 0;
    part.vertices[0].normal = ApiVector3(0, 0, 1);
    actorLights.positions[0] = ApiVector4(0, 0, -5, 10);
    actorLights.positions[1] = ApiVector4(0, 0, 5, 10);
    actorLights.positions[2] = ApiVector4(0, 0, -5, 10);
    actorLights.ambient = {0, 0, 0, 1};
    actorLights.colors[0] = {8, 4, 0, 1};
    actorLights.colors[1] = {0, 1, 0, 1};
    actorLights.colors[2] = {0, 0, 4, 1};
    demoFlags = 1;
    actor.drawAttachments();
    assert(clothPasses.empty());
    demoFlags = 0;
    actor.drawAttachments();
    assert(clothPasses.size() == 2 && clothPasses[0].texture == group.textures[0][0]);
    assert(clothPasses[0].cull == CullCounterClockwise && clothPasses[0].firstColor == 0xffff7f00);
    assert(clothPasses[1].cull == CullClockwise && clothPasses[1].firstColor == 0xff003f00);
    assert(part.vertices[0].normal.z == 1);
}

static void checkCapture()
{
    // Hold the simulation still while checking the two projected corners.
    Model actor;
    actor.setCloth(1);
    ModelAttachment &cloth = activeCloth[0];
    cloth.makeGrid(10, 12, 11, 15);
    cloth.init(&actor);
    apiIdentity(&actor.world);
    apiIdentity(&actor.bones[7].transform);
    apiIdentity(&actor.bones[13].transform);
    actor.bones[7].transform.rows[3].x = 0.5f;
    actor.bones[13].transform.rows[3].x = -0.5f;
    actor.bones[13].transform.rows[3].y = -24.5f;
    gameFlags = GamePaused | SplitScreen;
    clothPasses.clear();
    drawCamouflageCloth();
    assert((views == std::vector<int>{0, -1, 1, -1}));
    assert(clothPasses.size() == 2 && clothPasses[0].texture == captureTexture);
    assert(cloth.mesh[0].x == -0.5f && cloth.mesh[9].x == 0.5f && cloth.mesh[0].z == -10);
    assert(clothPasses[0].first.u == 80 && clothPasses[0].first.v == 120);
    assert(clothPasses[0].last.u == 320 && clothPasses[0].last.v == 480);
    assert(clothPasses[1].first.u == 400 && clothPasses[1].last.u == 640);
    assert(stages[AddressU] == Wrap && !texture);
    sessionConnected = 1;
    views.clear();
    drawCamouflageCloth();
    assert(views.empty() && clothPasses.size() == 3);
    assert(clothPasses.back().first.u == 160 && clothPasses.back().last.u == 640);
    actor.setCloth(0);
}

static unsigned *handles[] = {
    &distantShader, &actorShader, &shadowShader, &keyBlendShader, &poseShader,
    &camouflageShader, &legacyShader, &highlightShader, &vertexColorShader
};
static int created, failAt;
int CreateVertexShader(const unsigned *layout, const unsigned *program, unsigned *out, unsigned usage)
{
    const unsigned counts[] = {19, 94, 28, 95, 114, 31, 62, 78, 8};
    int i = created++;
    assert(i < 9 && out == handles[i] && !usage);
    assert((program[0] & 0xffff) == 0x2078 && (program[0] >> 16) == counts[i]);
    for (unsigned j = 0; j < counts[i]; ++j) {
        assert(program[1 + 4*j] == 0);
        assert((program[4 + 4*j] & 1) == (j + 1 == counts[i]));
    }
    unsigned stream = 0, sizes[3] = {};
    assert(layout[0] == 0x20000000);
    for (unsigned p = 0; layout[p] != ~0u; ++p) {
        unsigned word = layout[p];
        if (word >> 28 == 2) {
            stream = word & 0xff;
            assert(stream <= 2);
        } else {
            assert(word >> 28 == 4);
            switch ((word >> 16) & 255) {
            case 0x32: sizes[stream] += 12; break;
            case 0x22: case 0x45: sizes[stream] += 8; break;
            case 0x40: sizes[stream] += 4; break;
            default: assert(false);
            }
        }
    }
    assert(sizes[0] == (i == 8 ? 24 : 32));
    assert(sizes[1] == (i < 6 ? 20 : 0) && sizes[2] == (i == 3 ? 32 : 0));
    if (i == failAt)
        return -1;
    *out = 100 + i;
    return 0;
}

static void checkShaderCreation(Model &mesh)
{
    for (failAt = 0; failAt <= 9; ++failAt) {
        for (unsigned *handle : handles)
            *handle = 0;
        created = 0;
        int result = mesh.initShaders();
        assert(unsigned(result) == (failAt == 9 ? 1u : 0x80004005u));
        assert(created == (failAt == 9 ? 9 : failAt + 1));
        for (unsigned i = 0; i < 9; ++i)
            assert(*handles[i] == (int(i) < failAt ? 100 + i : 0));
        // The second handle alone guards all subsequent initialization.
        if (failAt >= 2) {
            int previous = created;
            assert(mesh.initShaders() == 1 && created == previous);
        }
    }
    for (unsigned *handle : handles)
        *handle = 0;
}

int main()
{
    initView();
    Model mesh;
    checkShaderCreation(mesh);
    guestCloth(mesh);
    apiIdentity(&mesh.world);
    mesh.world.rows[3] = {10, 20, 100, 1};
    checkLights(mesh);
    mesh.drawMesh();
    assert(passes.empty());
    actorShader = 1;
    poseShader = 2;
    distantShader = 3;
    keyBlendShader = 4;
    shadowShader = 5;
    camouflageShader = 6;
    states[ColorWriteEnable] = WriteAllColors;
    states[CullMode] = CullClockwise;
    states[AlphaReference] = 23;
    ModelGroup body = {};
    mesh.groups = &body;
    mesh.groupCount = mesh.lit = mesh.drawEnabled = 1;
    mesh.paletteCount = 2;
    mesh.paletteBase = 18;
    apiIdentity(&mesh.palette[0]);
    apiIdentity(&mesh.palette[1]);
    mesh.palette[0].rows[3].x = 7;
    mesh.palette[1].rows[3].y = 8;
    mesh.rootPosition.x = 2;
    body.variants = 5;
    body.materialCount = 3;
    body.materials[0].option = body.materials[0].strip = 1;
    body.materials[0].primitiveCount = 2;
    body.materials[0].vertexCount = 4;
    body.materials[1] = body.materials[2] = body.materials[0];
    body.materials[1].variant = 2;
    body.materials[2].option = 0;
    body.materials[2].hidden = 1;
    body.textures[0][0] = reinterpret_cast<Texture *>(&body);
    mesh.drawMesh();
    assert(mesh.visible && passes.size() == 1);
    assert(passes[0].shader == actorShader && !passes[0].blend && passes[0].depth);
    assert(passes[0].texture == body.textures[0][0] && passes[0].alpha == 127);
    assert(states[AlphaReference] == 23 && states[CullMode] == CullClockwise);
    assert(constants[0].w == 10 && constants[1].w == 20 && constants[2].w == 100);
    assert(constants[18].w == 7 && constants[22].w == 8);
    assert(constants[6].x == -10 && constants[8].x == -2);

    passes.clear();
    mesh.specialPose = mesh.depthPass = 1;
    mesh.drawMesh();
    assert(passes.size() == 2 && passes[1].shader == poseShader && !passes[1].blend);
    assert(!passes[0].write && passes[0].depth && passes[1].write && !passes[1].depth);
    mesh.depthPass = 0;
    mesh.forceDetail(2);
    mesh.drawMesh();
    assert(passes.back().shader == distantShader);
    mesh.forceDetail(2);
    mesh.fullShader = 1;
    mesh.drawMesh();
    assert(passes.back().shader == poseShader);
    mesh.drawShadowVolume();
    assert(passes.size() == 4);

    body.materials[0].splitKeys = 1;
    GraphicsBuffer from, to;
    body.buffers[1] = &from;
    body.buffers[2] = &to;
    mesh.blends[0] = {1, 2, 0.25f};
    for (int blend : {1, 2}) {
        passes.clear();
        mesh.blendMode = blend;
        mesh.drawMesh();
        assert(passes.size() == 2 && !passes[0].write && passes[1].write == WriteAllColors);
        for (auto &pass : passes) {
            assert(pass.shader == keyBlendShader && pass.source == &from && pass.target == &to);
            assert(pass.blend && pass.src == (blend == 1 ? BlendOne : SourceAlpha));
            assert(pass.dest == (blend == 1 ? BlendOne : InverseSourceAlpha));
        }
        assert(constants[17].x == 0.75f && constants[17].y == 0.25f);
    }
    assert(constants[5].w == 0.5f);

    passes.clear();
    mesh.depth = 99;
    mesh.drawShadowVolume();
    assert(passes.empty());
    mesh.depth = 100;
    mesh.drawShadowVolume();
    assert(passes.size() == 2 && passes[0].shader == shadowShader);
    assert(!passes[0].write && !passes[1].write && !passes[0].depth && !passes[1].depth);
    assert(passes[0].cull == CullClockwise && passes[0].stencil == StencilIncrement);
    assert(passes[1].cull == CullCounterClockwise && passes[1].stencil == StencilDecrement);
    assert(!body.materials[2].option && !states[StencilEnable] && states[StencilPass] == StencilKeep);
    assert(constants[4].w == 400 && constants[5].x == 0.5f);
    captureTexture = reinterpret_cast<Texture *>(&mesh);
    captureWidth = 640;
    captureHeight = 480;
    mesh.drawCamouflaged();
    assert(passes.size() == 3 && passes.back().texture == captureTexture);
    assert(passes.back().shader == camouflageShader && passes.back().address == Clamp && !texture);
    assert(stages[AddressU] == Wrap && stages[AddressV] == Wrap);
    assert(constants[13].x == 640 && constants[13].y == 480);

    BoneDescription skeleton[4] = {};
    mesh.skeleton = skeleton;
    mesh.boneCount = 4;
    for (int i = 0; i < 4; ++i) {
        skeleton[i].parent = i - 1;
        apiIdentity(&mesh.bones[i].transform);
        mesh.bones[i].transform.rows[3].x = i;
    }
    std::strcpy(skeleton[1].name, "01-jnt");
    std::strcpy(skeleton[3].name, "03-jnt");
    mesh.drawJointAxes();
    assert(lines.size() == 8 && lines[0].end.x == 0);
    assert(lines[4].start.x == 3 && lines[4].end.x == 1);
    assert(lines[5].end.x == 8 && lines[6].end.y == 5 && lines[7].end.z == 5);
    checkLegacy();
    checkCloth();
    checkCapture();
}
