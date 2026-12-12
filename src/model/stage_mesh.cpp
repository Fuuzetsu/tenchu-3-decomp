#include "linkage.h"
#include "model_frame.h"
#include "model_mesh.h"
#include "render.h"
#include "texture_cache.h"

extern "C" {
void *memcpy(void *out, const void *source, unsigned bytes);
int strcmp(const char *a, const char *b);
int sprintf(char *out, const char *format, ...);
}

DATA_SECTION unsigned stagePartIndex = 0;
DATA_SECTION unsigned stageOffset = 0;
DATA_SECTION unsigned char stageUploadPhase = 0;

struct StageVertex {
    float x, y, z;
    unsigned color;
    float u, v;
};

int StageMesh::upload(const unsigned char *data)
{
    int retVal = 0;
    unsigned id = currentGroup;
    int code;
    void *vertexPtr, *rest, *indexPtr;
    char textureFile[256];
    SurfaceDescription textureInfo;
    switch (stageUploadPhase) {
    case 0:
        if (id == 0) {
            memcpy(animatedTexture, data + stageOffset, 32);
            stageOffset += 32;
            lastGroup = *(const unsigned *)(data + stageOffset);
            stageOffset += 4;
        }
        ++stageUploadPhase;
        break;
    case 1:
        uploaded = 0;
        vertexCount[id] = *(const unsigned *)(data + stageOffset);
        stageOffset += 4;
        code = CreateVertexBuffer(vertexCount[id] * sizeof(StageVertex), 0, WorldTextureFormat, 0, &vertices[id]);
        if (code < 0)
            return 0;
        ++stageUploadPhase;
        // The first batch is copied as soon as the buffer exists.
    case 2:
        if (vertexCount[id] - uploaded > 8192) {
            code = LockVertexBuffer(vertices[id], 0, 0, &vertexPtr, 0);
            if (code < 0)
                return 0;
            memcpy((StageVertex *)vertexPtr + uploaded, data + stageOffset, 8192 * sizeof(StageVertex));
            UnlockBuffer(vertices[id]);
            stageOffset += 8192 * sizeof(StageVertex);
            uploaded += 8192;
        } else {
            code = LockVertexBuffer(vertices[id], 0, 0, &rest, 0);
            if (code < 0)
                return 0;
            memcpy((StageVertex *)rest + uploaded, data + stageOffset,
                   (vertexCount[id] - uploaded) * sizeof(StageVertex));
            UnlockBuffer(vertices[id]);
            stageOffset += (vertexCount[id] - uploaded) * sizeof(StageVertex);
            uploaded += vertexCount[id] - uploaded;
            ++stageUploadPhase;
        }
        break;
    case 3:
        indexCount[id] = *(const unsigned *)(data + stageOffset);
        stageOffset += 4;
        code = CreateIndexBuffer(indexCount[id] * 2, 0, Index16, 0, &indices[id]);
        if (code < 0)
            return 0;
        code = LockIndexBuffer(indices[id], 0, 0, &indexPtr, 0);
        if (code < 0)
            return 0;
        memcpy(indexPtr, data + stageOffset, indexCount[id] * 2);
        UnlockBuffer(indices[id]);
        stageOffset += indexCount[id] * 2;
        ++stageUploadPhase;
        break;
    case 4:
        partCount[id] = *(const unsigned *)(data + stageOffset);
        stageOffset += 4;
        memcpy(STAGE_PARTS(id), data + stageOffset, partCount[id] * sizeof(StagePart));
        stageOffset += partCount[id] * sizeof(StagePart);
        ++stageUploadPhase;
        break;
    case 5:
        for (stagePartIndex = 0; stagePartIndex < partCount[id]; ++stagePartIndex) {
            if (STAGE_PARTS(id)[stagePartIndex].name) {
                if (!strcmp(STAGE_PARTS(id)[stagePartIndex].name, "yajirusi") ||
                    !strcmp(STAGE_PARTS(id)[stagePartIndex].name, "0kusa_anim") ||
                    !strcmp(STAGE_PARTS(id)[stagePartIndex].name, "zsusuki")) {
                    if (strcmp(animatedTexture, "NONE"))
                        sprintf(textureFile, "%s.%s", animatedTexture, "dds");
                } else {
                    sprintf(textureFile, "%s.%s", STAGE_PARTS(id)[stagePartIndex].name, "dds");
                }
                STAGE_TEXTURES(id)[stagePartIndex] = textureCache.lookup(textureFile);
                if (STAGE_TEXTURES(id)[stagePartIndex]) {
                    GetLevelDesc(STAGE_TEXTURES(id)[stagePartIndex], 0, &textureInfo);
                    STAGE_FORMATS(id)[stagePartIndex] = textureInfo.format;
                }
            } else {
                STAGE_TEXTURES(id)[stagePartIndex] = 0;
            }
        }
        textureCount[id] = partCount[id];
        ++currentGroup;
        stageOffset = 0;
        stageUploadPhase = 0;
        retVal = 1;
        break;
    }
    return retVal;
}
