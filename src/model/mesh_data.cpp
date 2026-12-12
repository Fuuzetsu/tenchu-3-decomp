#include "linkage.h"
#include "model_mesh.h"
#include "model_pool.h"

extern "C" char *strcpy(char *dest, const char *source);
extern "C" unsigned strlen(const char *text);
extern "C" int strncmp(const char *a, const char *b, unsigned n);
extern "C" void *memcpy(void *dest, const void *source, unsigned bytes);

DATA_SECTION const char *paletteNames[] = {
    "00-jnt", "01-jnt", "02-jnt", "03-jnt", "04-jnt", "05-jnt",
    "06-jnt", "07-jnt", "08-jnt", "09-jnt", "10-jnt", "11-jnt",
    "12-jnt", "13-jnt", "14-jnt", "15-jnt", "16-jnt", "17-jnt",
    "18-jnt", "19-jnt", "20-jnt", "21-jnt", "22-jnt", "EX-06", 0
};

int paletteIndex(const char *name)
{
    int i;
    for (i = 0; paletteNames[i]; ++i) {
        if (!strncmp(paletteNames[i], name, strlen(paletteNames[i])))
            return i;
    }
    return -1;
}

void Model::setTextureFolder(const char *path, int index)
{
    if (path)
        strcpy(textureFolders[index], path);
}

void *makeIndexBuffer(void *device, int count, const void *data)
{
    void *ib, *output;
    int success = CreateIndexBuffer(count * 2, 0, 0x65, 0, &ib);
    if (success < 0)
        return 0;
    success = LockIndexBuffer(ib, 0, 0, &output, 0);
    if (success < 0)
        return 0;
    memcpy(output, data, count * 2);
    UnlockBuffer(ib);
    return ib;
}

int ModelAttachment::load(void *device, const unsigned char *data)
{
    int offset = 0;
    memcpy(mesh, data + offset, sizeof(mesh));
    offset += sizeof(mesh);
    memcpy(vertices, data + offset, sizeof(vertices));
    offset += sizeof(vertices);
    memcpy(indices, data + offset, sizeof(indices));
    offset += sizeof(indices);
    vertexCount = *(int *)(data + offset);
    offset += 4;
    indexCount = *(int *)(data + offset);
    offset += 4;
    unknown3208 = *(float *)(data + offset);
    offset += 4;
    unknown320c = *(float *)(data + offset);
    offset += 4;
    paletteSlot = *(int *)(data + offset);
    offset += 4;
    rows = *(int *)(data + offset);
    offset += 4;
    columns = *(int *)(data + offset);
    offset += 4;
    widthStep = *(float *)(data + offset);
    offset += 4;
    heightStep = *(float *)(data + offset);
    offset += 4;
    if (!grid && columns * rows == vertexCount)
        grid = 1;
    return offset;
}
