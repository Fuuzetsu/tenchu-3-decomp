// Trace individual draw passes with a synthetic mesh and translation-only view.
#include "controller.h"
#include "model_pool.h"
#include "model_render.h"
#include "screen_capture.h"
#include "test_view.h"
#include <cmath>
#include <cstring>
#include <vector>

Light lights[LightCount];
int dynamicLightCount, onlineEnabled, sessionConnected, sessionHost;
static unsigned attachmentDraws;
int Model::releaseAttachments() { return 0; }
void Model::drawAttachments() { ++attachmentDraws; }

ApiQuaternion::ApiQuaternion() {}
ApiVector4::ApiVector4(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
ApiVector3 &ApiVector3::operator+=(const ApiVector3 &v)
{
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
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
    assert(stream < 3 && stride == (stream == 1 ? 20 : 32));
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

int main()
{
    initView();
    Model mesh;
    guestCloth(mesh);
    apiIdentity(&mesh.world);
    mesh.world.rows[3] = {10, 20, 100, 1};
    checkLights(mesh);
    mesh.drawMesh();
    assert(!attachmentDraws && passes.empty());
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
    assert(attachmentDraws == 1 && mesh.visible && passes.size() == 1);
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
}
