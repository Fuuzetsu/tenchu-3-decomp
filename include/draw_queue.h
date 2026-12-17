#pragma once

#include "render.h"
#include "draw_packets.h"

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
    // Submission stores two extra words, but flush ignores both.
    int reservedState[2];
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
    int reservedState[2];
    unsigned width, height;
    Texture *textures[TextureCount];
    unsigned widths[TextureCount], heights[TextureCount];
    TextureVertex fan[3];
    int fanCount;

    DrawQueue();
    void initialize();
    void resetBlend();
    void unusedState(unsigned);
    void flush();
    void texturedQuad(const TexturedPacket *packet);
    void solidQuad(const SolidPacket *packet);
    void shadedQuad(const TexturedPacket *packet);
    void sprite(const SpritePacket *packet);
    void rectangle(const RectPacket *packet);
    void beginFan();
    void fanPoint(const FanPoint *point);
    void screenQuad(const ScreenPoint *points);
    void screenSprite(const TexturedPoint *points);
    void setBlend(unsigned alpha);
    void selectTexture(int slot);
    void clearTexture();
    void unusedPair(unsigned, unsigned);
    void insert(DrawCommand *command, float depth);
    Blend decodeBlend(unsigned alpha);
    void setTexture(int slot, Texture *texture, unsigned width, unsigned height);
    void removeTexture(int slot);
    void bindBase(int slot);
    void bindDetail(int slot);
};

extern DrawQueue drawQueue;
