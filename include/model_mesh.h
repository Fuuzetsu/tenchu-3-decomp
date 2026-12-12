#pragma once

#include "model.h"

// The mesh file interleaves fixed-function attributes and skinning data.
// Loading creates two separate vertex streams.
struct MeshVertex {
    float x, y, z, nx, ny, nz, u, v;
};
struct MeshSourceVertex : MeshVertex {
    float weights[3];
    unsigned short palette[4];
};
struct SkinVertex {
    unsigned short registers[4];
    float weights[3];
};

struct FileBone {
    char name[32], parentName[32];
    ApiMatrix inverseBind, bind;
    ApiVector3 unknownc0;
    unsigned char unknowncc[0x24];
    Vec4 externalPosition;
    int parent, firstChild, nextSibling, joint;
};

int paletteIndex(const char *name);
void *makeIndexBuffer(void *device, int count, const void *data);

extern "C" {
int __stdcall CreateVertexBuffer(unsigned bytes, unsigned usage, unsigned format,
                                 int pool, GraphicsBuffer **out);
int __stdcall CreateIndexBuffer(unsigned bytes, unsigned usage, unsigned format,
                                int pool, void **out);
int __stdcall LockVertexBuffer(GraphicsBuffer *buffer, unsigned start, unsigned bytes,
                               void **out, unsigned flags);
int __stdcall LockIndexBuffer(void *buffer, unsigned start, unsigned bytes,
                              void **out, unsigned flags);
int __stdcall UnlockBuffer(void *buffer);
}
