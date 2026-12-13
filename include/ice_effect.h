#pragma once

#include "stage.h"

template<int N> struct IceParticles {
    enum { Count = N };
    Vec4 position[Count], velocity[Count];
    short tile[Count];
    float size[Count];
    unsigned char alpha[Count];
    short timer[Count], phase[Count];
};

typedef IceParticles<30> IceMist;
typedef IceParticles<16> IceChips;

struct IceEffect : Task {
    const Vec4 *source;
    Vec4 direction, position;
    ModelLighting model;
    short phase, life, shattered;
    IceMist mist;
    IceChips chips;
    unsigned char id;
};

struct IceFragments : Task {
    Vec4 center, position[20], local[20][3], corners[20][3];
    Vec4 velocity[20], rotation[20], spin[20];
    unsigned char alpha[20];
    short timer[20], phase, life;
};

IceEffect *createIceEffect(const Vec4 *source, const Vec4 *direction);
void shatterIce(IceEffect *effect);
void updateIce(void *data);
void drawIce(void *data);
void updateIceMist(IceEffect *effect, IceMist *mist);
void drawIceMist(IceEffect *effect, IceMist *mist);
void renderIceMist(IceEffect *effect, IceMist *mist, int view);
void updateIceChips(IceEffect *effect, IceChips *chips);
void drawIceChips(IceEffect *effect, IceChips *chips);
void renderIceChips(IceEffect *effect, IceChips *chips, int view);
IceFragments *createIceFragments(const Vec4 *center);
void updateIceFragments(void *data);
void drawIceFragments(void *data);
void renderIceFragments(IceFragments *fragments);
