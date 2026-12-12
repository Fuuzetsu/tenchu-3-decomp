#include "block_pool.h"
#include "linkage.h"
#include "media_archive.h"
#include "model_frame.h"
#include "render.h"
#include "resource.h"
#include "texture_cache.h"

extern "C" {
void *memset(void *out, int value, unsigned size);
char *strcpy(char *out, const char *source);
char *strcat(char *out, const char *source);
unsigned strlen(const char *text);
int sprintf(char *out, const char *format, ...);
}

DATA_SECTION unsigned char stageOpenPhase = 0;
DATA_SECTION unsigned char geometryPhase = 0;
DATA_SECTION char geometryPath[512] = {};
DATA_SECTION void *geometryData = 0;

StageMesh::StageMesh()
{
    memset(this, 0, sizeof(*this));
}

StageMesh::~StageMesh()
{
    close();
}

void StageMesh::setName(const char *filename)
{
    strcpy(name, filename);
}

int StageMesh::open(void *graphicsDevice, const char *filename)
{
    int ok = 0;
    int dot;
    switch (stageOpenPhase) {
    case 0:
        if (loaded)
            return 1;
        device = graphicsDevice;
        sprintf(textureGroup, "%s%s", mediaRoot, filename);
        for (dot = strlen(textureGroup) - 1; dot >= 0; --dot) {
            if (textureGroup[dot] == '.') {
                textureGroup[dot] = 0;
                break;
            }
        }
        strcat(textureGroup, ".con");
        ++stageOpenPhase;
    case 1:
        if (textureCache.loadGroup(textureGroup, 0x100000))
            ++stageOpenPhase;
        ok = 0;
        break;
    case 2:
        if (loadStageGeometry(filename, this))
            ++stageOpenPhase;
        ok = 0;
        break;
    case 3:
        loaded = 1;
        stageOpenPhase = 0;
        ok = 1;
        break;
    }
    return ok;
}

int StageMesh::close()
{
    if (!loaded)
        return 1;
    textureCache.releaseGroup(textureGroup);
    releaseStageGeometry(this);
    loaded = 0;
    return 1;
}

int loadStageGeometry(const char *filename, StageMesh *mesh)
{
    int success = 0;
    unsigned offset;
    char suffix[512];
    switch (geometryPhase) {
    case 0:
        mesh->currentGroup = 0;
        ++geometryPhase;
    case 1:
        sprintf(geometryPath, "%s%s", mediaRoot, filename);
        for (offset = strlen(geometryPath); offset > 0; --offset) {
            if (geometryPath[offset] == '.') {
                sprintf(suffix, "%s%1d%s", "_0", mesh->currentGroup, ".bgm");
                strcpy(geometryPath + offset, suffix);
                break;
            }
        }
        ++geometryPhase;
    case 2:
        if (stageArchive.pollRead(geometryPath, &geometryData))
            ++geometryPhase;
        break;
    case 3:
        if (mesh->upload((unsigned char *)geometryData))
            ++geometryPhase;
        break;
    case 4:
        resourcePool.release(&geometryData);
        geometryPhase = 1;
        if (mesh->currentGroup > mesh->lastGroup) {
            geometryPhase = 0;
            success = 1;
        }
        break;
    }
    return success;
}

int releaseStageGeometry(StageMesh *mesh)
{
    unsigned j = 0;
    unsigned i = 0;
    for (i = 0; i <= mesh->lastGroup; ++i) {
        if (mesh->vertices[i]) {
            releaseGraphicsResource(mesh->vertices[i]);
            mesh->vertices[i] = 0;
        }
        if (mesh->indices[i]) {
            releaseGraphicsResource(mesh->indices[i]);
            mesh->indices[i] = 0;
        }
    }
    return 1;
}
