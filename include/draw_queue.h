#pragma once

#include "render.h"

struct ColorVertex {
    float x, y, z, rhw;
    unsigned color;
};

struct TextureVertex {
    float x, y, z, rhw;
    unsigned color;
    float u, v;
};

enum Blend {
    Opaque = 1, Translucent, Additive, Subtractive, Clamped, SpecialPass
};

enum CommandType {
    Line = 2, Triangle = 4, Strip = 5, TexturedQuad = 7, SolidQuad = 8
};

struct DrawCommand {
    union {
        TextureVertex textured[4];
        ColorVertex solid[4];
    };
    int vertexCount;
    CommandType type;
    int texture;
    Blend blend;
    int unknown80, unknown84;
    unsigned shade;
    DrawCommand *next;
};

struct DrawQueue {
    enum { Capacity = 1024, TextureCount = 266 };
    DrawCommand commands[Capacity];
    DrawCommand *first;
    int count;
    int selected;
    Blend blend;
    int unknown24010, unknown24014;
    unsigned width, height;
    Texture *textures[TextureCount];
    unsigned widths[TextureCount], heights[TextureCount];
    TextureVertex strip[3];
    int stripCount;

    DrawQueue();
    void resetBlend();
    void unusedState(unsigned);
    void flush();
    void beginStrip();
    void setBlend(unsigned alpha);
    void selectTexture(int slot);
    void clearTexture();
    void unusedPair(unsigned, unsigned);
    void insert(DrawCommand *command, float depth);
    Blend decodeBlend(unsigned alpha);
    void bindBase(int slot);
    void bindDetail(int slot);
};

extern DrawQueue drawQueue;
