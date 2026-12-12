// Exercise the legacy cache, MSH loader and material draws against i.con.
// The caller supplies one independently validated file per record.
#include "block_pool.h"
#include "legacy_files.h"
#include "model_cache.h"
#include "model_mesh.h"
#include "texture_cache.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <vector>

static_assert(sizeof(LegacyMaterial) == 124);
struct Buffer : GraphicsBuffer {
    std::vector<unsigned char> bytes;
    bool locked;
};
struct Texture { int slot; };
TextureIndex::~TextureIndex() {}
BlockPool resourcePool;
int modelHighlight;
static Buffer buffers[2];
static Texture objects[16], detail;
static Texture *bound, *overlay;
static unsigned stageOps[32];
static std::vector<unsigned char> meshData;
static int reads, releases, frees;

extern "C" int _stricmp(const char *a, const char *b) { return strcasecmp(a, b); }
extern "C" int _strnicmp(const char *a, const char *b, unsigned size) { return strncasecmp(a, b, size); }

unsigned char *readLegacyFile(const char *)
{
    assert(++reads == 1);
    return meshData.data();
}

void BlockPool::release(void **handle)
{
    assert(*handle == meshData.data() && ++frees == 1);
    *handle = nullptr;
}

int CreateVertexBuffer(unsigned bytes, unsigned usage, unsigned format, int pool, GraphicsBuffer **out)
{
    assert(bytes && !usage && !pool && (format == WorldNormalFormat || format == WorldTextureFormat));
    buffers[0].bytes.resize(bytes);
    *out = buffers;
    return 0;
}

int CreateIndexBuffer(unsigned bytes, unsigned usage, unsigned format, int pool, void **out)
{
    assert(bytes && !usage && !pool && format == Index16);
    buffers[1].bytes.resize(bytes);
    *out = &buffers[1];
    return 0;
}

int LockVertexBuffer(GraphicsBuffer *buffer, unsigned start, unsigned bytes, void **out, unsigned flags)
{
    Buffer *b = static_cast<Buffer *>(buffer);
    assert(!start && !bytes && !flags && !b->locked);
    b->locked = true;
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
    assert(releases < 2 && buffer == &buffers[releases++]);
    return 0;
}

static void emit(const void *data, unsigned length) { assert(std::fwrite(data, 1, length, stdout) == length); }
static void emitInt(int word) { emit(&word, 4); }
static void read(void *data, unsigned size) { assert(std::fread(data, 1, size, stdin) == size); }

int SetTexture(unsigned stage, Texture *texture)
{
    assert(stage < 2);
    (stage ? overlay : bound) = texture;
    return 0;
}
int SetStageState(unsigned stage, StageState state, unsigned value)
{
    assert(stage == 1 && (state == ColorOp || state == AlphaOp));
    stageOps[state] = value;
    return 0;
}
int DrawIndexedPrimitive(unsigned type, unsigned first, unsigned count, unsigned start, unsigned primitives)
{
    assert(bound && type == TriangleList);
    assert(stageOps[AlphaOp] == stageOps[ColorOp]);
    assert(stageOps[ColorOp] == (overlay ? AddSmooth : DisableStage));
    assert(!overlay || overlay == &detail);
    emitInt(first);
    emitInt(count);
    emitInt(start);
    emitInt(primitives);
    emitInt(bound->slot);
    emitInt(overlay != nullptr);
    bound = nullptr;
    return 0;
}

static void checkMesh(unsigned length)
{
    int stride, materials, id;
    char path[44];
    read(&stride, 4);
    read(&materials, 4);
    read(&id, 4);
    read(path, 44);
    reads = releases = frees = 0;
    for (int i = 0; i < 16; ++i) {
        objects[i].slot = i;
        textureCache.slots[i].texture = &objects[i];
        read(textureCache.slots[i].name, 32);
    }
    meshData.resize(length);
    read(meshData.data(), length);
    LegacyModel mesh, copy;
    const char *name = id < 0 ? path : legacyFiles[id];
    assert(!_stricmp(name, path));
    int mode = stride == 24 ? LegacyColors : LegacyNormals;
    assert(mesh.open(buffers, name, mode));
    assert(legacyFileIndex(&mesh) == id);
    assert(mesh.stride == stride && mesh.materialCount == materials && mesh.textureCount == materials);
    assert(mesh.format == (stride == 24 ? WorldTextureFormat : WorldNormalFormat));
    assert(mesh.ownsBuffers && !mesh.shared && mesh.vertices == &buffers[0] && mesh.indices == &buffers[1]);
    emitInt(mesh.vertexCount);
    emitInt(mesh.indexCount);
    for (const Buffer &b : buffers) {
        assert(!b.locked);
        emit(b.bytes.data(), b.bytes.size());
    }
    emit(mesh.materials, materials * sizeof(LegacyMaterial));
    for (int i = 0; i < materials; ++i) {
        assert(mesh.textures[i]);
        emitInt(mesh.textures[i]->slot);
    }
    copy.slot = 73;
    assert(copy.open(buffers, name, mode));
    assert(copy.shared && !copy.ownsBuffers && copy.slot == 73 && copy.vertices == mesh.vertices);
    assert(legacyCache.head->references == 2 && reads == 1 && frees == 1);
    for (int highlight = 0; highlight < 2; ++highlight) {
        modelHighlight = highlight;
        for (int i = 0; i < materials; ++i) {
            copy.drawMaterial(i);
            assert(!overlay && stageOps[AlphaOp] == DisableStage && stageOps[ColorOp] == DisableStage);
        }
    }
    assert(copy.close(0) && legacyCache.head->references == 1 && !releases);
    assert(mesh.close(0) && !legacyCache.head && releases == 2 && !mesh.ownsBuffers);
}

int main()
{
    LegacyModel *instances[100];
    for (int i = 0; i < 100; ++i) {
        instances[i] = acquireLegacyInstance();
        assert(instances[i] && instances[i]->slot == i + 1);
    }
    assert(!acquireLegacyInstance());
    releaseLegacyInstance(instances[49]);
    assert(acquireLegacyInstance() == instances[49] && instances[49]->slot == 50);
    stageOps[AlphaOp] = stageOps[ColorOp] = DisableStage;
    drawQueue.textures[265] = &detail;
    unsigned size;
    while (std::fread(&size, 4, 1, stdin) == 1) {
        assert(size > 0 && size <= 0x1000000);
        checkMesh(size);
    }
}
