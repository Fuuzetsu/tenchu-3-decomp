#pragma once

// Xbox API values consumed by the game's 2D renderer.
struct Texture;

enum RenderState {
    AlphaBlendEnable = 59, AlphaTestEnable = 60, SourceBlend = 62,
    DestinationBlend = 63, DepthWriteEnable = 64, ShadeMode = 66,
    BlendOperation = 74, FogStart = 94, FogEnd = 95, FogColor = 138,
    DepthEnable = 143, CullMode = 147
};

enum StageState {
    AddressU = 0, AddressV = 1, ColorOp = 12, ColorArg1 = 14, ColorArg2 = 15,
    AlphaOp = 16, AlphaArg1 = 18, AlphaArg2 = 19
};

enum {
    Flat = 0x1d00, Gouraud = 0x1d01,
    SourceAlpha = 0x302, InverseSourceAlpha = 0x303,
    Add = 0x8006, ReverseSubtract = 0x800b,
    Wrap = 1, Clamp = 3, Modulate = 4, Modulate4x = 6,
    SelectArg2 = 3, UseTexture = 2, UseDiffuse = 0,
    LineList = 2, TriangleList = 5, TriangleStrip = 6,
    ColorFormat = 0x44, TextureFormat = 0x144
};

extern "C" {
int __stdcall D3DXCreateTextureFromFileInMemoryEx(
    void *device, const void *data, unsigned size, unsigned width, unsigned height,
    unsigned levels, unsigned usage, int format, int pool, unsigned filter,
    unsigned mipFilter, unsigned colorKey, void *info, void *palette, Texture **texture);
unsigned __stdcall releaseTexture(Texture *texture);
int __stdcall SetRenderState(RenderState state, unsigned value);
int __stdcall SetTexture(unsigned stage, Texture *texture);
int __stdcall GetStageState(unsigned stage, StageState state, unsigned *value);
int __stdcall SetStageState(unsigned stage, StageState state, unsigned value);
int __stdcall SetVertexShader(unsigned format);
int __stdcall DrawPrimitiveUP(unsigned type, unsigned count, const void *vertices, unsigned stride);
}
