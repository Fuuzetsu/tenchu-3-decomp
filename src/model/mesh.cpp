#include "linkage.h"
#include "model_mesh.h"
#include "model_motion.h"
#include "model_pool.h"
#include "render.h"

extern void *graphicsDevice;
extern "C" {
void *memcpy(void *out, const void *source, unsigned bytes);
void *memset(void *out, int fill, unsigned bytes);
char *strcpy(char *dest, const char *source);
int strcmp(const char *a, const char *b);
int _stricmp(const char *a, const char *b);
int sprintf(char *dest, const char *format, ...);
}

// One file is processed at a time. The cache calls back into this
// routine until all the groups, bones, cloth and textures are bound.
DATA_SECTION GraphicsBuffer *keyStreams[30] = {};
DATA_SECTION const MeshSourceVertex *sourceVertices = 0;
DATA_SECTION ModelMaterial meshMaterials[30] = {};
DATA_SECTION void *meshIndices = 0;
DATA_SECTION GraphicsBuffer *skinStream = 0;
DATA_SECTION GraphicsBuffer *meshStream = 0;
DATA_SECTION int keyCount = 0;
DATA_SECTION int materialsRead = 0;
DATA_SECTION int verticesRead = 0;
DATA_SECTION int indicesRead = 0;
DATA_SECTION int meshOffset = 0;
DATA_SECTION int meshGroup = 0;

enum { PositionNormalUV = 0x112 };

int Model::loadMesh(const unsigned char *data)
{
    int i = 0, index = 0, k = 0, l = 0;
    {
        FileBone fileBones[35];
        int status;
        if (!meshPhase) {
            meshGroup = 0;
            meshOffset = 0;
            indicesRead = 0;
            verticesRead = 0;
            materialsRead = 0;
            keyCount = 0;
            meshStream = 0;
            skinStream = 0;
            meshIndices = 0;
            memset(meshMaterials, 0, sizeof(meshMaterials));
            groupCount = *(const int *)(data + meshOffset);
            meshOffset += 4;
            groups = modelPool.acquireGroups();
            ++meshPhase;
        }
        if (meshPhase == 1) {
            if (groupPhase == 0) {
                if (vertexPhase == 0) {
                    verticesRead = *(const int *)(data + meshOffset);
                    meshOffset += 4;
                    sourceVertices = (const MeshSourceVertex *)(data + meshOffset);
                    meshOffset += verticesRead * sizeof(MeshSourceVertex);
                    ++vertexPhase;
                }
                if (vertexPhase == 1) {
                    status = CreateVertexBuffer(verticesRead * sizeof(MeshVertex), 0, PositionNormalUV,
                                                0, &meshStream);
                    if (status < 0)
                        return 0;
                    MeshVertex *out;
                    status = LockVertexBuffer(meshStream, 0, 0, (void **)&out, 0);
                    if (status < 0)
                        return 0;
                    for (index = 0; index < verticesRead; ++index) {
                        out[index].x = sourceVertices[index].x;
                        out[index].y = sourceVertices[index].y;
                        out[index].z = sourceVertices[index].z;
                        out[index].nx = sourceVertices[index].nx;
                        out[index].ny = sourceVertices[index].ny;
                        out[index].nz = sourceVertices[index].nz;
                        out[index].u = sourceVertices[index].u;
                        out[index].v = sourceVertices[index].v;
                    }
                    UnlockBuffer(meshStream);
                    ++vertexPhase;
                    return 0;
                }
                // Four palette indices address three shader constants per matrix.
                if (vertexPhase == 2) {
                    status = CreateVertexBuffer(verticesRead * sizeof(SkinVertex), 0, 0, 0, &skinStream);
                    if (status < 0)
                        return 0;
                    SkinVertex *out;
                    status = LockVertexBuffer(skinStream, 0, 0, (void **)&out, 0);
                    if (status < 0)
                        return 0;
                    for (index = 0; index < verticesRead; ++index) {
                        out[index].registers[0] = paletteBase + sourceVertices[index].palette[0] * 3;
                        out[index].registers[1] = paletteBase + sourceVertices[index].palette[1] * 3;
                        out[index].registers[2] = paletteBase + sourceVertices[index].palette[2] * 3;
                        out[index].registers[3] = paletteBase + sourceVertices[index].palette[3] * 3;
                        out[index].weights[0] = sourceVertices[index].weights[0];
                        out[index].weights[1] = sourceVertices[index].weights[1];
                        out[index].weights[2] = sourceVertices[index].weights[2];
                    }
                    UnlockBuffer(skinStream);
                    ++vertexPhase;
                    return 0;
                }
                if (vertexPhase == 3) {
                    indicesRead = *(const int *)(data + meshOffset);
                    meshOffset += 4;
                    meshIndices = makeIndexBuffer(device, indicesRead, data + meshOffset);
                    if (!meshIndices)
                        return 0;
                    meshOffset += indicesRead * 2;
                    ++vertexPhase;
                }
                if (vertexPhase == 4) {
                    materialsRead = *(const int *)(data + meshOffset);
                    meshOffset += 4;
                    memcpy(meshMaterials, data + meshOffset, materialsRead * sizeof(ModelMaterial));
                    meshOffset += materialsRead * sizeof(ModelMaterial);
                    ++vertexPhase;
                }
                if (vertexPhase == 5) {
                    vertexPhase = 0;
                    ++groupPhase;
                    return 0;
                }
            }
            if (groupPhase == 1)
                ++groupPhase;
            if (groupPhase == 2) {
                if (meshMaterials[0].splitKeys) {
                    int verticesPerKey = 0;
                    MeshVertex *mesh, *stream;
                    unsigned mask;
                    GraphicsBuffer *buffers[30];
                    for (index = 0; index < materialsRead; ++index) {
                        meshMaterials[index].option = 1;
                        verticesPerKey += meshMaterials[index].vertexCount;
                    }
                    keyCount = verticesRead / verticesPerKey;
                    verticesRead /= keyCount;
                    for (index = 0; index < keyCount; ++index) {
                        status = CreateVertexBuffer(verticesRead * sizeof(MeshVertex), 0, PositionNormalUV,
                                                    0, &keyStreams[index]);
                        if (status < 0)
                            return 0;
                    }
                    status = LockVertexBuffer(meshStream, 0, 0, (void **)&mesh, 0);
                    if (status < 0)
                        return 0;
                    for (index = 0; index < keyCount; ++index) {
                        status = LockVertexBuffer(keyStreams[index], 0, 0, (void **)&stream, 0);
                        if (status < 0)
                            return 0;
                        for (k = 0; k < verticesRead; ++k) {
                            stream[k].x = mesh[index * verticesRead + k].x;
                            stream[k].y = mesh[index * verticesRead + k].y;
                            stream[k].z = mesh[index * verticesRead + k].z;
                            stream[k].nx = mesh[index * verticesRead + k].nx;
                            stream[k].ny = mesh[index * verticesRead + k].ny;
                            stream[k].nz = mesh[index * verticesRead + k].nz;
                            stream[k].u = mesh[index * verticesRead + k].u;
                            stream[k].v = mesh[index * verticesRead + k].v;
                        }
                        UnlockBuffer(keyStreams[index]);
                    }
                    UnlockBuffer(meshStream);
                    // Expand compact key streams into their original sparse slots.
                    mask = meshMaterials[0].keys;
                    index = 0;
                    while (mask) {
                        mask >>= 1;
                        ++index;
                    }
                    mask = meshMaterials[0].keys;
                    keyCount = index;
                    k = 0;
                    for (index = 0; index < keyCount; ++index) {
                        if ((mask >> index) & 1) {
                            buffers[index] = keyStreams[k];
                            ++k;
                        } else
                            buffers[index] = 0;
                    }
                    for (index = 0; index < keyCount; ++index)
                        keyStreams[index] = buffers[index];
                } else
                    keyCount = 0;

                // The original visits all thirty entries, including unused ones.
                groups[meshGroup].variants = 0;
                for (index = 0; index < 30; ++index)
                    groups[meshGroup].variants |= 1 << meshMaterials[index].variant;
                groups[meshGroup].vertexCount = verticesRead;
                groups[meshGroup].indexCount = indicesRead;
                groups[meshGroup].materialCount = materialsRead;
                groups[meshGroup].bufferCount = keyCount;
                groups[meshGroup].primary = meshStream;
                groups[meshGroup].secondary = skinStream;
                groups[meshGroup].indices = meshIndices;
                for (index = 0; index < 30; ++index) {
                    groups[meshGroup].buffers[index] = keyStreams[index];
                    groups[meshGroup].materials[index] = meshMaterials[index];
                    if (groups[meshGroup].materials[index].hidden)
                        groups[meshGroup].materials[index].option = 0;
                    if (!strcmp(groups[meshGroup].materials[index].name, "Cloth"))
                        groups[meshGroup].materials[index].option = 0;
                    keyStreams[index] = 0;
                }
                indicesRead = 0;
                verticesRead = 0;
                materialsRead = 0;
                keyCount = 0;
                meshStream = 0;
                skinStream = 0;
                meshIndices = 0;
                ++meshGroup;
                groupPhase = 0;
                if (meshGroup >= groupCount) {
                    ++meshPhase;
                    groupPhase = 0;
                    return 0;
                }
            }
        }
        if (meshPhase == 2) {
            int sizes[32];
            const char *files[32];
            char fullName[256];
            boneCount = *(const int *)(data + meshOffset);
            meshOffset += 4;
            skeleton = modelPool.acquireSkeleton();
            memcpy(fileBones, data + meshOffset, boneCount * sizeof(FileBone));
            meshOffset += boneCount * sizeof(FileBone);
            memset(bones, 0, boneCount * sizeof(ModelBone));
            memset(skeleton, 0, boneCount * sizeof(BoneDescription));
            for (i = 0; i < boneCount; ++i) {
                skeleton[i].inverseBind = fileBones[i].inverseBind;
                skeleton[i].bind = fileBones[i].bind;
                skeleton[i].externalPosition.x = fileBones[i].externalPosition.x;
                skeleton[i].externalPosition.y = fileBones[i].externalPosition.y;
                skeleton[i].externalPosition.z = fileBones[i].externalPosition.z;
                strcpy(skeleton[i].name, fileBones[i].name);
                strcpy(skeleton[i].parentName, fileBones[i].parentName);
                skeleton[i].firstChild = fileBones[i].firstChild;
                skeleton[i].parent = fileBones[i].parent;
                skeleton[i].nextSibling = fileBones[i].nextSibling;
                skeleton[i].paletteIndex = paletteIndex(skeleton[i].name);
                if (skeleton[i].paletteIndex != -1)
                    ++paletteCount;
                skeleton[i].joint = identifyJoint(skeleton[i].name);
                bones[i].translation = 0;
                bones[i].blend = 1;
            }
            attachmentCount = *(const int *)(data + meshOffset);
            meshOffset += 4;
            for (i = 0; i < attachmentCount; ++i) {
                attachments[i] = modelPool.acquireAttachment();
                meshOffset += attachments[i]->load(device, data + meshOffset);
            }
            meshOffset += 4; // Combined DDS byte count.
            textureCount = *(const int *)(data + meshOffset);
            meshOffset += 4;
            for (i = 0; i < textureCount; ++i) {
                sizes[i] = *(const int *)(data + meshOffset);
                meshOffset += 4;
                files[i] = (const char *)data + meshOffset;
                meshOffset += 32;
            }
            for (i = 0; i < textureCount; ++i) {
                status = D3DXCreateTextureFromFileInMemoryEx(
                    graphicsDevice, data + meshOffset, sizes[i],
                    -1, -1, 1, 0, -1, 0, 1, 1, 0, 0, 0, &textures[i]);
                if (status < 0)
                    textures[i] = 0;
                meshOffset += sizes[i];
            }
            for (i = 0; i < groupCount; ++i) {
                for (index = 0; index < groups[i].materialCount; ++index) {
                    for (k = 0; k < 3; ++k) {
                        if (textureFolders[k][0])
                            sprintf(fullName, "%s\\%s.dds", textureFolders[k], groups[i].materials[index].texture);
                        else
                            sprintf(fullName, "%s.dds", groups[i].materials[index].texture);
                        for (l = 0; l < textureCount; ++l) {
                            if (!_stricmp(fullName, files[l])) {
                                groups[i].textures[k][index] = textures[l];
                                break;
                            }
                        }
                    }
                }
            }
            mapModelJoints(skeleton);
            meshPhase = 0;
            groupPhase = 0;
            vertexPhase = 0;
            meshReady = 1;
            return 1;
        }
        return 0;
    }
}
