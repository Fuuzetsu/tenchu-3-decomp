#include "render.h"

struct StencilVertex {
    float x, y, z, rhw;
    unsigned color;

    void set(float x, float y, float z, float rhw, unsigned color);
    static unsigned format();
};

void drawStencilShade(void *device, unsigned color)
{
    StencilVertex vertices[4];
    vertices[0].set(0, 0, 0, 1, color);
    vertices[1].set(0, 480, 0, 1, color);
    vertices[2].set(640, 0, 0, 1, color);
    vertices[3].set(640, 480, 0, 1, color);
    SetRenderState(SourceBlend, SourceAlpha);
    SetRenderState(DestinationBlend, InverseSourceAlpha);
    SetRenderState(StencilEnable, 1);
    SetRenderState(StencilFunction, CompareLess);
    SetRenderState(DepthEnable, 0);
    SetRenderState(CullMode, 0);
    SetTexture(0, 0);
    SetVertexShader(StencilVertex::format());
    DrawPrimitiveUP(TriangleStrip, 2, vertices, sizeof(StencilVertex));
    SetRenderState(DepthEnable, 1);
    SetRenderState(StencilEnable, 0);
}

void StencilVertex::set(float x, float y, float z, float rhw, unsigned color)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->rhw = rhw;
    this->color = color;
}

unsigned StencilVertex::format()
{
    return ColorFormat;
}
