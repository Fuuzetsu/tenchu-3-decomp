// Load one complete stage from g.con with delayed I/O and texture lookups.
#include "fixture_queue.h"
#include "model_frame.h"
#include "model_mesh.h"
#include "resource.h"
#include "screen.h"
#include "texture_cache.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static_assert(sizeof(StagePart) == 80);
struct Buffer : GraphicsBuffer {
    std::vector<unsigned char> bytes;
    unsigned locks;
    bool locked;
};
struct Texture { std::string name; unsigned format; };
static Buffer buffers[12];
static Texture objects[1800];
static unsigned created, releases, lookups, closed, groupLoads, pending, reads;
static std::string group;
static void **entry;

BlockPool resourcePool;
TextureCache textureCache;
FileQueue fileQueue;
char mediaRoot[512] = "D:\\Media\\";
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
TextureIndex::~TextureIndex() {}
ApiVector3::ApiVector3() {}
extern "C" int _stricmp(const char *a, const char *b) { return strcasecmp(a, b); }

void BlockPool::allocate(void **handle, unsigned size)
{
    assert(!*handle && size);
    *handle = std::malloc(size);
    assert(*handle);
}

void BlockPool::resize(void **handle, unsigned size)
{
    *handle = std::realloc(*handle, size);
    assert(*handle);
}

void BlockPool::release(void **handle)
{
    assert(*handle && !pending);
    if (entry) {
        assert(handle == entry);
        entry = nullptr;
    }
    std::free(*handle);
    *handle = nullptr;
}

unsigned FileQueue::transfer(FileOperation op, const char *path, void **out, unsigned size, unsigned offset)
{
    assert(op == ReadExisting && !std::strcmp(path, "g.con") && !offset && size == 0x81400);
    assert(std::fread(*out, 1, size, stdin) == size);
    return size;
}

int FileQueue::enqueue(FileOperation op, const char *path, void **out, unsigned size, unsigned offset)
{
    assert(op == ReadExisting && !std::strcmp(path, "g.con") && !entry && !pending);
    unsigned header[2];
    assert(std::fread(header, sizeof(unsigned), 2, stdin) == 2);
    assert(header[0] == offset && header[1] == size);
    assert(std::fread(*out, 1, size, stdin) == size);
    entry = out;
    pending = 2;
    ++reads;
    return 17;
}

unsigned FileQueue::poll(int index)
{
    assert(index == 17 && pending);
    return --pending == 0;
}

int TextureCache::loadGroup(const char *path, int flags)
{
    assert(path == group && flags == 0x100000 && !closed);
    return ++groupLoads == 2;
}

void TextureCache::releaseGroup(const char *path)
{
    assert(path == group && ++closed == 1 && !releases);
}

Texture *TextureCache::lookup(const char *path)
{
    assert(lookups < 1800 && groupLoads == 2);
    objects[lookups] = {path, 1 + lookups % 250};
    return &objects[lookups++];
}

int GetLevelDesc(Texture *texture, unsigned level, SurfaceDescription *out)
{
    assert(!level && texture == &objects[lookups - 1]);
    out->format = texture->format;
    return 0;
}

int CreateVertexBuffer(unsigned bytes, unsigned usage, unsigned format, int pool, GraphicsBuffer **out)
{
    assert(bytes && !usage && !pool && format == WorldTextureFormat);
    assert(created < 12 && created % 2 == 0);
    buffers[created].bytes.resize(bytes);
    *out = &buffers[created++];
    return 0;
}

int CreateIndexBuffer(unsigned bytes, unsigned usage, unsigned format, int pool, void **out)
{
    assert(bytes && !usage && !pool && format == Index16);
    assert(created < 12 && created % 2 == 1);
    buffers[created].bytes.resize(bytes);
    *out = &buffers[created++];
    return 0;
}
int LockVertexBuffer(GraphicsBuffer *buffer, unsigned start, unsigned bytes, void **out, unsigned flags)
{
    Buffer *b = static_cast<Buffer *>(buffer);
    assert(!start && !bytes && !flags && !b->locked);
    b->locked = true;
    ++b->locks;
    *out = b->bytes.data();
    return 0;
}
int LockIndexBuffer(void *b, unsigned start, unsigned bytes, void **out, unsigned flags)
{
    return LockVertexBuffer(static_cast<Buffer *>(b), start, bytes, out, flags);
}
int UnlockBuffer(void *buffer)
{
    Buffer *b = static_cast<Buffer *>(buffer);
    assert(b->locked);
    b->locked = false;
    return 0;
}
unsigned releaseGraphicsResource(void *buffer)
{
    assert(closed && releases < created && buffer == &buffers[releases++]);
    return 0;
}

static void emit(const void *data, unsigned length)
{
    assert(std::fwrite(data, 1, length, stdout) == length);
}

short currentStage;
unsigned gameFlags, screenEffects;
static unsigned states[148], stageStates[22];
static unsigned streamGroup, transforms, boundsTests, pass;
static bool reject, probe;
static Texture *bound, *expectedWall;
static float u, v;

ApiMatrix::ApiMatrix(float a, float b, float c, float d, float e, float f, float g, float h,
                     float i, float j, float k, float l, float m, float n, float o, float p)
{
    assert(a == 1 && f == 1 && k == 1 && p == 1);
    assert(!b && !c && !d && !e && !g && !h && !i && !j && !l && !m && !n && !o);
    std::memset(this, 0, sizeof(*this));
    for (int t = 0; t < 4; ++t)
        elements[t][t] = 1;
}
ApiVector3::ApiVector3(float x, float y, float z) : x(x), y(y), z(z) {}

int SetRenderState(RenderState key, unsigned value)
{
    if (key == FogEnable && value)
        assert(!(screenEffects & FogOverride));
    states[key] = value;
    return 0;
}

int SetStageState(unsigned stage, StageState key, unsigned value)
{
    assert(stage == 0);
    stageStates[key] = value;
    return 0;
}

int SetTransform(TransformSlot slot, const Matrix4 *matrix)
{
    if (slot == WorldSlot) {
        assert(matrix->elements[3][3] == 1);
        ++transforms;
    } else {
        assert(slot == TextureSlot0 && stageStates[TextureTransformFlags] == 2);
        u = matrix->elements[2][0];
        v = matrix->elements[2][1];
    }
    return 0;
}
int SetVertexShader(unsigned format)
{
    assert(format == WorldTextureFormat);
    return 0;
}
int SetStreamSource(unsigned stream, void *buffer, unsigned stride)
{
    assert(!stream && stride == 24);
    streamGroup = (static_cast<Buffer *>(buffer) - buffers) / 2;
    assert(streamGroup < reads && buffer == &buffers[2 * streamGroup]);
    return 0;
}
int SetIndices(void *buffer, unsigned base)
{
    assert(!base && buffer == &buffers[2 * streamGroup + 1]);
    return 0;
}
int SetTexture(unsigned stage, Texture *texture)
{
    assert(!stage && texture);
    if (expectedWall) {
        assert(texture == expectedWall);
        expectedWall = nullptr;
    }
    bound = texture;
    return 0;
}

int stageBoundsOutsideView(const ApiVector3 &lo, const ApiVector3 &hi)
{
    assert(lo.x <= hi.x && lo.y <= hi.y && lo.z <= hi.z);
    ++boundsTests;
    return reject;
}

int DrawIndexedPrimitive(unsigned type, unsigned first, unsigned count, unsigned start, unsigned primitives)
{
    assert(!reject && type == TriangleStrip && bound && states[FogEnable]);
    assert(states[AlphaTestEnable] && states[AlphaFunction] == CompareGreaterEqual);
    assert(states[DepthEnable] && states[AlphaBlendEnable] && !states[LightingEnable]);
    assert(stageStates[ColorOp] == Modulate && stageStates[AlphaOp] == Modulate);
    bool transformed = stageStates[TextureTransformFlags] != 0;
    if (probe)
        return 0;
    unsigned words[] = {pass, streamGroup, first, count, start, primitives,
                        unsigned(bound - objects), states[AlphaReference], states[DestinationBlend],
                        states[DepthWriteEnable], states[CullMode], stageStates[TextureTransformFlags]};
    float offsets[] = {transformed ? u : 0, transformed ? v : 0};
    emit(words, sizeof(words));
    emit(offsets, sizeof(offsets));
    return 0;
}

static void testDraw(StageMesh &mesh)
{
    unsigned active = 0;
    for (unsigned g = 0; g < reads; ++g)
        for (unsigned p = 0; p < mesh.partCount[g]; ++p) {
            const StagePart &part = mesh.parts[g * StageMesh::GroupStride + p];
            active += part.vertexCount > 0 && part.indexCount > 0;
        }
    deferredStage.reset();
    mesh.draw();
    assert(mesh.drawn && mesh.culled == 0 && mesh.visible == int(boundsTests));
    assert(deferredStage.count <= 1 && transforms == 1 && !states[FogEnable]);
    mesh.draw();
    assert(transforms == 1); // Already drawn in this view.
    pass = 1;
    deferredStage.draw();
    assert(!deferredStage.count && !states[FogEnable] && states[AlphaReference] == 1);
    assert(!states[CullMode] && states[DepthWriteEnable] && !stageStates[TextureTransformFlags]);
    assert(states[DestinationBlend] == InverseSourceAlpha);
    probe = true;
    if (!std::strcmp(mesh.animatedTexture, "st03suimen") && reads == 2) {
        // Resume on a negative texture slot. This must rebind the previous wall.
        bound = nullptr;
        assert(mesh.parts[300].texture == -4 && mesh.parts[209].texture == 206);
        expectedWall = mesh.textures[206];
        mesh.drawDeferred(1, 0);
        assert(bound && !expectedWall);
    }
    if (!std::strcmp(mesh.animatedTexture, "zsusuki") || !std::strcmp(mesh.animatedTexture, "st05grass")) {
        for (unsigned g = 0; g < reads; ++g)
            for (unsigned p = 0; p < mesh.partCount[g]; ++p) {
                StagePart &part = mesh.parts[g * StageMesh::GroupStride + p];
                if (std::strcmp(part.name, "0kusa_anim") && std::strcmp(part.name, "zsusuki"))
                    continue;
                for (int frame = 2; frame <= 21; ++frame) {
                    mesh.drawDeferred(g, p);
                    assert(u == float((frame - 1) / 10) * 0.25f && v == 0);
                }
            }
    }
    reject = true;
    gameFlags = SplitScreen;
    screenEffects = FogOverride;
    boundsTests = 0;
    mesh.draw();
    assert(!mesh.visible && mesh.culled == int(active) && boundsTests == active && !deferredStage.count);
}

int main(int argc, char **argv)
{
    assert(argc == 2 && stageArchive.loadIndex("g.con", &resourcePool));
    StageMesh mesh;
    std::string name = std::string(argv[1]) + ".bgm";
    group = std::string(mediaRoot) + argv[1] + ".con";
    mesh.setName(name.c_str());
    unsigned polls = 0;
    while (!mesh.open(&mesh, mesh.name))
        assert(!mesh.loaded && ++polls < 1000);
    assert(mesh.device == &mesh && mesh.loaded && mesh.open(nullptr, nullptr));
    assert(mesh.lastGroup < 6 && mesh.currentGroup == reads && mesh.lastGroup + 1 == reads);
    assert(!entry && !pending && created == reads * 2);
    emit(mesh.animatedTexture, 32);
    emit(&mesh.lastGroup, 4);
    unsigned expected = 2, slot = 0;
    for (unsigned g = 0; g < reads; ++g) {
        Buffer &v = buffers[g * 2], &i = buffers[g * 2 + 1];
        assert(mesh.vertices[g] == &v && mesh.indices[g] == &i);
        assert(!v.locked && !i.locked && v.locks == (mesh.vertexCount[g] + 8191) / 8192 && i.locks == 1);
        assert(v.bytes.size() == 24 * mesh.vertexCount[g] && i.bytes.size() == 2 * mesh.indexCount[g]);
        expected += 3 + 4 + v.locks + 1; // Read, upload phases, release.
        emit(&mesh.vertexCount[g], 4);
        emit(v.bytes.data(), v.bytes.size());
        emit(&mesh.indexCount[g], 4);
        emit(i.bytes.data(), i.bytes.size());
        unsigned start = g * StageMesh::GroupStride;
        assert(mesh.partCount[g] == mesh.textureCount[g] && start + mesh.partCount[g] <= 1800);
        emit(&mesh.partCount[g], 4);
        emit(mesh.parts + start, mesh.partCount[g] * sizeof(StagePart));
        for (unsigned j = 0; j < mesh.partCount[g]; ++j) {
            Texture *t = mesh.textures[start + j];
            assert(t == &objects[slot++] && t->format == mesh.formats[start + j]);
            emit(t->name.c_str(), t->name.size() + 1);
        }
    }
    currentStage = !std::strncmp(argv[1], "ST", 2) ? std::atoi(argv[1] + 2) : 0;
    testDraw(mesh);
    assert(slot == lookups && polls == expected && mesh.close() && !mesh.loaded && mesh.close());
    assert(releases == created && closed == 1);
    for (unsigned i = 0; i < reads; ++i)
        assert(!mesh.vertices[i] && !mesh.indices[i]);
    stageArchive.close();
}
