#include "model_mesh.h"
#include "render.h"
#include "texture_cache.h"

extern "C" void *memcpy(void *dest, const void *source, unsigned size);
extern "C" int sprintf(char *dest, const char *format, ...);

Texture *TextureCache::lookup(const char *name)
{
    int index = find(name);
    if (index < 0)
        return 0;
    return slots[index].texture;
}

int LegacyModel::loadMesh(const unsigned char *data)
{
    if (mode == LegacyNormals || mode == LegacyHighlight) {
        stride = 32;
        format = WorldNormalFormat;
    }
    if (mode == LegacyColors) {
        stride = 24;
        format = WorldTextureFormat;
    }
    int i = 0;
    int at = 0;
    void *verts, *triangles;
    int status;
    char image[256];

    vertexCount = *(int *)(data + at);
    at += 4;
    status = CreateVertexBuffer(stride * vertexCount, 0, format, 0, &vertices);
    if (status < 0)
        return 0;
    status = LockVertexBuffer(vertices, 0, 0, &verts, 0);
    if (status < 0)
        return 0;
    memcpy(verts, data + at, stride * vertexCount);
    UnlockBuffer(vertices);
    at += stride * vertexCount;

    indexCount = *(int *)(data + at);
    at += 4;
    status = CreateIndexBuffer(indexCount * 2, 0, Index16, 0, &indices);
    if (status < 0)
        return 0;
    status = LockIndexBuffer(indices, 0, 0, &triangles, 0);
    if (status < 0)
        return 0;
    memcpy(triangles, data + at, indexCount * 2);
    UnlockBuffer(indices);
    at += indexCount * 2;

    materialCount = *(int *)(data + at);
    at += 4;
    for (i = 0; i < materialCount; ++i) {
        materials[i].firstTriangle = ((const int *)(data + at))[0];
        materials[i].triangleCount = ((const int *)(data + at))[1];
        materials[i].firstVertex = ((const int *)(data + at))[2];
        materials[i].vertexCount = ((const int *)(data + at))[3];
        materials[i].textureIndex = ((const int *)(data + at))[4];
        memcpy(materials[i].textureName, data + at + 20, 32);
        if (mode == LegacyNormals || mode == LegacyHighlight) {
            memcpy(&materials[i].diffuse, data + at + 52, 68);
            at += 120;
        }
        if (mode == LegacyColors) {
            materials[i].color = ((const unsigned *)(data + at))[13];
            at += 56;
        }
    }
    if (mode == LegacyNormals || mode == LegacyHighlight) {
        for (i = 0; i < materialCount; ++i) {
            materials[i].diffuse.z = 0.5f;
            materials[i].diffuse.y = 0.5f;
            materials[i].diffuse.x = 0.5f;
            materials[i].ambient.z = 0.25f;
            materials[i].ambient.y = 0.25f;
            materials[i].ambient.x = 0.25f;
        }
    }
    for (i = 0; i < materialCount; ++i) {
        if (materials[i].textureName) {
            sprintf(image, "%s.%s", materials[i].textureName, "dds");
            textures[i] = textureCache.lookup(image);
        } else {
            textures[i] = 0;
        }
    }
    textureCount = materialCount;
    ownsBuffers = 1;
    return 1;
}
