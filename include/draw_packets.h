#pragma once

// Coordinates in the game's drawing packets have four fractional bits.
// The fourth word of each position is skipped when submitting a vertex.
struct PacketPosition {
    int x, y, z;
    float w;
};

struct PacketUV {
    short u, v;
};

struct PacketColor {
    unsigned rgba;
    float q;
};

struct PacketST {
    float s, t;
};

enum PacketFlag {
    SmoothShading = 0x08,
    EnableBlend = 0x40,
    FixedUV = 0x100
};

struct TexturedPacket {
    PacketPosition position[4];
    PacketColor color[4];
    PacketST st[4];
    PacketUV uv[4];
    unsigned flags;
    unsigned texture, unknown98[2];
};

struct SolidPacket {
    PacketPosition position[4];
    PacketColor color;
    unsigned flags;
};

struct SpritePacket {
    PacketPosition corners[2];
    PacketUV uv[2];
    unsigned rgba;
    unsigned flags;
    int texture, width, height, unknown3c;
};

struct RectPacket {
    PacketPosition corners[2];
    unsigned rgba;
    unsigned flags;
    unsigned unknown28[2];
};

struct FanPoint {
    PacketPosition position;
    unsigned rgba;
    unsigned flags;
    PacketUV uv;
    unsigned unknown1c;
};

struct ScreenPoint {
    float x, y, z;
    unsigned color;

    void setPosition(float x, float y, float z);
};

struct TexturedPoint {
    float x, y, z;
    unsigned color;
    float u, v;

    void set(float x, float y, float z, unsigned color, float u, float v);
};

unsigned toARGB(unsigned rgba);
void prepareSprite(SpritePacket *packet, int corners);
