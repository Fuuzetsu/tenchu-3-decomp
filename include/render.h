#pragma once

// Xbox API values consumed by the game renderers.
struct Texture;

enum RenderState {
    DepthFunction = 57, AlphaFunction = 58, AlphaBlendEnable = 59, AlphaTestEnable = 60,
    AlphaReference = 61, SourceBlend = 62,
    DestinationBlend = 63, DepthWriteEnable = 64, DitherEnable = 65, ShadeMode = 66,
    ColorWriteEnable = 67, StencilPass = 69, StencilFunction = 70, BlendOperation = 74,
    FogEnable = 92, FogTableMode = 93, FogStart = 94, FogEnd = 95, LightingEnable = 102,
    SpecularEnable = 103, ColorVertexEnable = 105, AmbientColor = 115, FogColor = 138, FillMode = 139,
    DepthEnable = 143, StencilEnable = 144, CullMode = 147, EdgeAntialias = 151,
    MultisampleAntialias = 152, YuvEnable = 160
};

enum StageState {
    AddressU = 0, AddressV = 1, MagFilter = 3, MinFilter = 4,
    ColorOp = 12, ColorArg1 = 14, ColorArg2 = 15,
    AlphaOp = 16, AlphaArg1 = 18, AlphaArg2 = 19, TextureTransformFlags = 21
};

enum {
    CompareLess = 0x201, CompareLessEqual = 0x203, CompareGreaterEqual = 0x206, CompareAlways = 0x207,
    StencilKeep = 0x1e00, StencilIncrement = 0x1e02, StencilDecrement = 0x1e03,
    WriteAllColors = 0x01010101, Index16 = 0x65, CullClockwise = 0x900,
    FillSolid = 0x1b02, Flat = 0x1d00, Gouraud = 0x1d01,
    BlendOne = 1, SourceAlpha = 0x302, InverseSourceAlpha = 0x303,
    Add = 0x8006, ReverseSubtract = 0x800b,
    Wrap = 1, Clamp = 3, LinearFilter = 2, Modulate = 4, Modulate2x = 5, Modulate4x = 6,
    DisableStage = 1, SelectArg1 = 2, AddSmooth = 11, SelectArg2 = 3, UseTexture = 2, UseDiffuse = 0,
    PointList = 1, LineList = 2, LineStrip = 4, TriangleList = 5, TriangleStrip = 6,
    TriangleFan = 7, QuadList = 8,
    WorldColorFormat = 0x42, WorldNormalFormat = 0x112, WorldTextureFormat = 0x142, ColorFormat = 0x44, TextureFormat = 0x144
};

struct Surface;
struct Matrix4;
enum TransformSlot { ViewSlot = 0, ProjectionSlot = 1, TextureSlot0 = 2, WorldSlot = 6 };

extern "C" {
int __stdcall D3DXCreateTextureFromFileInMemoryEx(
    void *device, const void *data, unsigned size, unsigned width, unsigned height,
    unsigned levels, unsigned usage, int format, int pool, unsigned filter,
    unsigned mipFilter, unsigned colorKey, void *info, void *palette, Texture **texture);
unsigned __stdcall releaseGraphicsResource(void *resource);
int __stdcall GetRenderState(RenderState state, unsigned *value);
int __stdcall SetTransform(TransformSlot slot, const Matrix4 *matrix);
int __stdcall GetTransform(TransformSlot slot, Matrix4 *matrix);
int __stdcall SetRenderState(RenderState state, unsigned value);
int __stdcall SetTexture(unsigned stage, Texture *texture);
int __stdcall GetStageState(unsigned stage, StageState state, unsigned *value);
int __stdcall SetStageState(unsigned stage, StageState state, unsigned value);
int __stdcall SetVertexShader(unsigned format);
int __stdcall DrawPrimitiveUP(unsigned type, unsigned count, const void *vertices, unsigned stride);
}

enum { LinearARGB = 0x12, ClearColor = 0xf0, CullCounterClockwise = 0x901 };
extern "C" {
int __stdcall CreateTexture(unsigned width, unsigned height, unsigned levels, unsigned usage,
                            unsigned format, unsigned pool, Texture **texture);
int __stdcall GetSurfaceLevel(Texture *texture, unsigned level, Surface **surface);
int __stdcall GetDepthStencilSurface(Surface **surface);
int __stdcall GetBackBuffer(unsigned index, unsigned type, Surface **surface);
int __stdcall CopyRects(Surface *src, const void *rects, unsigned count, Surface *dest, const void *points);
int __stdcall SetRenderTarget(Surface *target, Surface *depth);
int __stdcall Clear(unsigned count, const void *rects, unsigned flags, unsigned color, float depth, unsigned stencil);
int __stdcall SetBufferScale(float x, float y);
}

struct Viewport {
    unsigned x, y, width, height;
    float minDepth, maxDepth;
};

extern "C" int __stdcall SetViewport(const Viewport *viewport);

extern "C" {
int __stdcall SetPixelShader(unsigned shader);
int __stdcall BeginVisibilityTest();
int __stdcall EndVisibilityTest(unsigned index);
int __stdcall GetVisibilityTestResult(unsigned index, unsigned *pixels, void *time);
int __stdcall DrawIndexedPrimitiveUP(unsigned type, unsigned minimum, unsigned count, unsigned primitives,
                                    const void *indices, unsigned format, const void *vertices, unsigned stride);
int __stdcall DrawIndexedPrimitive(unsigned type, unsigned minimum, unsigned count,
                                  unsigned startIndex, unsigned primitives);
}
extern "C" {
int __stdcall SetStreamSource(unsigned stream, void *buffer, unsigned stride);
int __stdcall SetIndices(void *buffer, unsigned base);
}
extern "C" int __stdcall SetVertexShaderConstant(int first, const void *values, unsigned count);

struct SurfaceDescription {
    unsigned format, type, usage, size, multisample, width, height;
};
extern "C" int __stdcall GetLevelDesc(Texture *texture, unsigned level, SurfaceDescription *description);
extern "C" int __stdcall CreateVertexShader(const unsigned *declaration, const unsigned *program,
                                          unsigned *shader, unsigned usage);
