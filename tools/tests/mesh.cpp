// Capture the buffers submitted by the game's S4 loader. check_mesh.py
// independently parses and validates the input before running this harness.
#include "model_mesh.h"
#include "model_motion.h"
#include "model_pool.h"
#include "render.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

static_assert(sizeof(FileBone) == 272 && sizeof(BoneDescription) == 224);
static_assert(sizeof(MeshVertex) == 32 && sizeof(SkinVertex) == 20 && sizeof(MeshSourceVertex) == 52);
static_assert(sizeof(ModelMaterial) == 76 && sizeof(AttachmentVertex) == 64);

ApiVector3::ApiVector3() {}
ApiMatrix::ApiMatrix() {}
ApiQuaternion::ApiQuaternion() {}

struct Buffer : GraphicsBuffer {
    std::vector<unsigned char> bytes;
    bool locked = false;
};
struct Texture {
    const void *data;
    unsigned bytes;
};
static Buffer allocations[5 * 33];
static Texture images[32];
static int allocationCount, imageCount;
void *graphicsDevice = &allocationCount;
extern int meshOffset;

extern "C" int _stricmp(const char *a, const char *b) { return strcasecmp(a, b); }

static Buffer *allocate(unsigned bytes)
{
    assert(allocationCount < 5 * 33);
    Buffer *out = &allocations[allocationCount++];
    out->bytes.resize(bytes);
    return out;
}

int CreateVertexBuffer(unsigned bytes, unsigned usage, unsigned format, int pool, GraphicsBuffer **out)
{
    assert(!usage && !pool && (format == 0 || format == 0x112));
    *out = allocate(bytes);
    return 0;
}

int CreateIndexBuffer(unsigned bytes, unsigned usage, unsigned format, int pool, void **out)
{
    assert(!usage && !pool && format == 0x65);
    *out = allocate(bytes);
    return 0;
}

int LockVertexBuffer(GraphicsBuffer *buffer, unsigned start, unsigned bytes, void **out, unsigned flags)
{
    Buffer *b = static_cast<Buffer *>(buffer);
    assert(b && !b->locked && !start && !bytes && !flags);
    b->locked = true;
    *out = b->bytes.data();
    return 0;
}

int LockIndexBuffer(void *buffer, unsigned start, unsigned bytes, void **out, unsigned flags)
{
    return LockVertexBuffer(static_cast<Buffer *>(buffer), start, bytes, out, flags);
}

int UnlockBuffer(void *buffer)
{
    Buffer *b = static_cast<Buffer *>(buffer);
    assert(b->locked);
    b->locked = false;
    return 0;
}

int D3DXCreateTextureFromFileInMemoryEx(void *device, const void *data, unsigned size,
    unsigned width, unsigned height, unsigned levels, unsigned usage, int format, int pool,
    unsigned filter, unsigned mipFilter, unsigned colorKey, void *info, void *palette, Texture **out)
{
    assert(device == graphicsDevice && width == ~0u && height == ~0u && levels == 1);
    assert(!usage && format == -1 && !pool && filter == 1 && mipFilter == 1);
    assert(!colorKey && !info && !palette && imageCount < 32 && !std::memcmp(data, "DDS ", 4));
    images[imageCount] = {data, size};
    *out = &images[imageCount++];
    return 0;
}

static void emit(const void *data, unsigned bytes)
{
    assert(std::fwrite(data, 1, bytes, stdout) == bytes);
}

static void emitInt(int value)
{
    emit(&value, 4);
}

static void emitBuffer(void *p)
{
    auto *buffer = static_cast<Buffer *>(p);
    assert(buffer && !buffer->locked);
    emit(buffer->bytes.data(), buffer->bytes.size());
}

// Set the view to identity and sample either side of each detail threshold.
ApiMatrix modelViewTransform;
ApiMatrix ApiMatrix::operator*(const ApiMatrix &view) const
{
    assert(view.rows[3].w == 1 && view.rows[3].z == 0);
    return *this;
}

int GetTransform(TransformSlot slot, Matrix4 *matrix)
{
    assert(slot == ViewSlot);
    *matrix = {};
    for (int i = 0; i < 4; ++i)
        matrix->elements[i][i] = 1;
    return 0;
}

static ModelGroup *boundGroup;
static int groupIndex, textureIndex, cullMode;
static unsigned streamMask;

int SetStreamSource(unsigned stream, void *buffer, unsigned stride)
{
    assert(stream <= 1 && stride == (stream ? sizeof(SkinVertex) : sizeof(MeshVertex)));
    assert(buffer == (stream ? boundGroup->secondary : boundGroup->primary));
    streamMask |= 1 << stream;
    return 0;
}

int SetIndices(void *buffer, unsigned base)
{
    assert(buffer == boundGroup->indices && !base);
    streamMask |= 4;
    return 0;
}

int SetPixelShader(unsigned shader)
{
    assert(!shader);
    streamMask |= 8;
    return 0;
}

int SetTexture(unsigned stage, Texture *texture)
{
    assert(!stage);
    textureIndex = texture ? texture - images : -1;
    return 0;
}

int SetRenderState(RenderState state, unsigned value)
{
    assert(state == CullMode);
    cullMode = value;
    return 0;
}

int DrawIndexedPrimitive(unsigned type, unsigned first, unsigned count, unsigned start, unsigned primitives)
{
    assert(streamMask == 15 && cullMode >= 0 && textureIndex >= -1);
    emitInt(groupIndex);
    emitInt(type);
    emitInt(first);
    emitInt(count);
    emitInt(start);
    emitInt(primitives);
    emitInt(cullMode);
    emitInt(textureIndex);
    textureIndex = cullMode = -2;
    return 0;
}

static void drawVariants(Model &model)
{
    model.enableDetail(1);
    static_cast<Matrix4 &>(model.world) = {};
    for (int i = 0; i < 4; ++i)
        model.world.elements[i][i] = 1;
    for (int depth : {0, 999, 1000, 1799, 1800, 2499, 2500, 4000}) {
        model.world.rows[3].z = depth;
        model.updateDetail();
        emitInt(model.detail);
        for (int layer = 0; layer < 3; ++layer) {
            model.setTextureSet(layer);
            for (groupIndex = 0; groupIndex < model.groupCount; ++groupIndex) {
                boundGroup = &model.groups[groupIndex];
                streamMask = 0;
                boundGroup->bind(model.device);
                assert(streamMask == 15);
                textureIndex = cullMode = -2;
                boundGroup->draw(model.device, model.detail, -1, model.textureSet);
            }
        }
    }
    model.enableDetail(0);
    model.forceDetail(3);
    model.updateDetail();
    assert(!model.detailOverride);
    emitInt(model.detail);
    model.updateDetail();
    emitInt(model.detail);
}

int main(int argc, char **argv)
{
    assert(argc == 2);
    std::vector<unsigned char> data(std::atoi(argv[1]));
    assert(std::fread(data.data(), 1, data.size(), stdin) == data.size());
    Model model;
    model.device = graphicsDevice;
    model.paletteBase = 18;
    model.setTextureFolder("tex1", 1);
    model.setTextureFolder("tex2", 2);
    int phase = 0;
    do {
        assert(phase < 20 && !model.loadMesh(data.data()));
        assert(!model.meshReady && model.vertexPhase == (phase % 4 < 2 ? phase % 4 + 2 : 0));
        assert(model.groupPhase == (phase % 4 == 2));
        ++phase;
    } while (model.meshPhase != 2);
    assert(phase == 4 * model.groupCount && model.loadMesh(data.data()));
    assert(model.meshReady && !model.meshPhase && !model.groupPhase && !model.vertexPhase);
    emitInt(model.groupCount);
    for (int i = 0; i < model.groupCount; ++i) {
        ModelGroup &group = model.groups[i];
        emitInt(group.vertexCount);
        emitInt(group.indexCount);
        emitInt(group.materialCount);
        emitInt(group.bufferCount);
        emitBuffer(group.primary);
        emitBuffer(group.secondary);
        emitBuffer(group.indices);
        for (int n = 0; n < group.bufferCount; ++n) {
            emitInt(group.buffers[n] != nullptr);
            if (group.buffers[n])
                emitBuffer(group.buffers[n]);
        }
        for (int n = 0; n < group.materialCount; ++n) {
            emit(&group.materials[n], sizeof(ModelMaterial));
            for (int layer = 0; layer < 3; ++layer) {
                Texture *image = group.textures[layer][n];
                emitInt(image ? image - images : -1);
            }
        }
    }
    emitInt(model.boneCount);
    emitInt(model.paletteCount);
    for (int i = 0; i < model.boneCount; ++i) {
        const BoneDescription &bone = model.skeleton[i];
        assert(jointToBone[bone.joint] == i && boneToJoint[i] == bone.joint);
        assert(!model.bones[i].translation && model.bones[i].blend);
        emit(bone.name, 32);
        emit(bone.parentName, 32);
        emit(&bone.inverseBind, 64);
        emit(&bone.bind, 64);
        emit(&bone.externalPosition, 12);
        emitInt(bone.parent);
        emitInt(bone.firstChild);
        emitInt(bone.nextSibling);
        emitInt(bone.joint);
        emitInt(bone.paletteIndex);
    }
    emitInt(model.attachmentCount);
    for (int i = 0; i < model.attachmentCount; ++i) {
        ModelAttachment *part = model.attachments[i];
        emit(part->mesh, sizeof(part->mesh));
        emit(part->vertices, sizeof(part->vertices));
        emit(part->indices, sizeof(part->indices));
        emitInt(part->vertexCount);
        emitInt(part->indexCount);
        emit(&part->unknown3208, 4);
        emit(&part->unknown320c, 4);
        emitInt(part->paletteSlot);
        emitInt(part->rows);
        emitInt(part->columns);
        emit(&part->widthStep, 4);
        emit(&part->heightStep, 4);
        emitInt(part->grid);
    }
    assert(model.textureCount == imageCount);
    emitInt(imageCount);
    for (int i = 0; i < imageCount; ++i) {
        assert(model.textures[i] == &images[i]);
        emitInt(images[i].bytes);
        emit(images[i].data, images[i].bytes);
    }
    emitInt(meshOffset);
    drawVariants(model);
}
