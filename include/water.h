#pragma once

#include "game_math.h"
#include "packet_api.h"
#include "task.h"

struct RippleParameters {
    int column, row;
    float amplitude;
    int period, length, speed;
    float decay;
};

struct Ripple {
    float loss;
    unsigned short phase;
    short delay;
    int radius, column, row, period, length, speed;
    float amplitude, decay;
    unsigned short active, once;
};

struct WaterDrop {
    Vec4 position, tail, delta;
    float dx, dz;
    unsigned short active, once;
    RippleParameters splash;
};

struct ApiVector4;
struct WaterUV { float u, v; };
struct WaterController;
struct Water : Task {
    Matrix4 *source;
    Vec4 rotation, position;
    Ripple ripples[24];
    unsigned char unknown464[0x1e00];
    short phase, intensity, unknown2268, hold;
    float wave[256];
    Vec4 points[65][65];
    Vec4 unknown12e7c[65][65];
    Vec4 normals[65][65];
    WaterUV texcoords[65][65];
    int distances[131][131];
    int frame;
    WaterDrop drops[10];
    int unknown4d23c;
    unsigned short clearHeights, unknown4d242, flags, unknown4d246;
    float fade;
    int wait;
    WaterController *owner;
    int unknown4d254;
};

void resetWaterDelay();
PacketCursor *drawWaterGrid(PacketCursor *cursor, const Vec4 *points, const WaterUV *coords);
void projectWaterPoint(ApiVector4 *out, const Vec4 *point);
PacketCursor *queueWaterFan(PacketCursor *cursor, const Vec4 *point, const WaterUV *coords,
                            int index, int last);

Water *createWater(Matrix4 *source, WaterController *owner);
void initWaterGrid(Water *water);
void startWater(void *task);
void updateWater(void *task);
void redrawWater(void *task);
void updateWaterNormals(Water *water);
void updateWaterUVs(Water *water);
void waterTexcoord(WaterUV *out, const Vec4 *normal, float x, float y);
double rippleSample(Water *water, float amplitude, unsigned char phase);
void initRipple(Ripple *ripple);
void updateRipple(Water *water, Ripple *ripple, float *heights);
Ripple *addRipple(Water *water, int column, int row, float amplitude, int period,
                  int length, int speed, float decay);
Ripple *acquireRipple(Water *water);

PacketCursor *updateWaterDrops(PacketCursor *cursor, Water *water);
PacketCursor *redrawWaterDrops(PacketCursor *cursor, Water *water);
PacketCursor *advanceWaterDrop(PacketCursor *cursor, WaterDrop *drop, Water *water);
PacketCursor *drawWaterDrop(PacketCursor *cursor, WaterDrop *drop);
void resetWaterDrop(WaterDrop *drop);
WaterDrop *addWaterDrop(Water *water, const Vec4 *start, const Vec4 *end,
                        const RippleParameters *splash);

struct WaterController {
    unsigned char unknown00[0x3c];
    unsigned flags;
    unsigned char unknown40[0x2c];
    Water *water;
    RippleParameters splash;
};

PacketCursor *controlWater(Water *water, PacketCursor *cursor);
PacketCursor *waterPacketState(Water *water, PacketCursor *cursor);
void closeWater(Water *water);
