#pragma once

#include "actor_sound.h"

struct AmbientSound : Task {
    Vec4 position;
    int delay, lastFrame, phase;
    unsigned char active;
};

struct RiverSegment {
    float startX, startZ, endX, endZ, height;
    unsigned short sound, channel;
    unsigned interval;
    short radius;
};

struct RiverSound : AmbientSound {
    union { Vec4 end; float low[4]; };
    union { Vec4 start; float high[4]; };
    int played;
    unsigned short channel, ownsChannel;
    const RiverSegment *segment;
};

struct HiveSound : AmbientSound {
    int played;
    unsigned short channel, ownsChannel, sound;
    unsigned interval;
    int unknown50;
};


void startAmbientSounds();
void stopAmbientSounds();
void unregisterAmbient(AmbientSound *sound);
int registerAmbient(AmbientSound *sound);
void startRiverSounds(int count, int delay, const RiverSegment *list);
void startHiveSounds(int count, int delay, unsigned short channel, unsigned short sound,
                     unsigned interval, const float *points);
void startStage3Sound();
void startWaterfallSounds();
void startStage17Sound();

float ambientLevels(SoundLocations *positions, unsigned short *left, unsigned short *right, float scale);
void pointLevels(unsigned short *left, unsigned short *right, const Vec4 *source, const Vec4 *listener, float scale);
int playPointSound(int sound, const Vec4 *source, const Vec4 *listener);
void playPlayerSoundAt(int sound, unsigned short *left, unsigned short *right, const Vec4 *source);
void riverLevels(unsigned short *left, unsigned short *right, float distance, short radius, float scale);
void hiveLevels(unsigned short *left, unsigned short *right, float scale, float distance);
float nearestRiverPoint(Vec4 *out, const Vec4 *listener, const Vec4 *start, const Vec4 *end);

extern int ambientCount;
extern unsigned ambientCameraFlags;
extern AmbientSound *ambientSounds[16];

// Legacy channel hooks share the retail return-one body.
int resetAmbientChannel(unsigned short channel);
int setAmbientLevels(unsigned short channel, unsigned short left, unsigned short right);
void updateRiverSound(void *data);
void updateHiveSound(void *data);
void orderRiverEnds(RiverSound *sound);
