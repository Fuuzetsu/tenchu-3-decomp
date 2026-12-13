#pragma once

#include "cut_sprites.h"
#include "replay_effects.h"
#include "sphere_glow.h"

struct EnchantArcs {
    Vec4 point[10][8], rotation[10];
    float angle[10], speed[10], width[10][8];
    short life[10], phase[10];
};

enum EnchantMode { EnchantGrowing, EnchantSteady, EnchantFading };

struct Enchantment : Task {
    ModelLighting *model;
    short joint;
    Vec4 *source;
    Vec4 center;
    float radius;
    short time, mode;
    CutSprites<40> sparks;
    EnchantArcs arcs;
    SphereGlow *inner, *outer;
    unsigned char id;
};

struct EnchantFlash {
    float angle, speed, radius;
    unsigned char alpha;
    short life, phase;
};

struct EnchantDust {
    Vec4 position[30], velocity[30];
    float radius[30];
    unsigned char alpha[30];
    short life[30], phase[30];
};

struct EnchantBurst : Task {
    Vec4 center;
    short time;
    EnchantFlash flash;
    EnchantDust dust;
};

void updateEnchantment(void *data);
void changeEnchant(Enchantment *effect, short mode);
void updateEnchant(void *data);
void drawEnchantment(void *data);
void stepEnchantSparks(Enchantment *effect, CutSprites<40> *sprites);
void stepEnchantArcs(Enchantment *effect, EnchantArcs *bolt);
void drawEnchantSparks(Enchantment *effect, CutSprites<40> *sprites);
void drawEnchantArcs(Enchantment *effect, EnchantArcs *bolt);
void renderEnchantSparks(Enchantment *effect, CutSprites<40> *sprites, int screen);
void renderEnchantArcs(Enchantment *effect, EnchantArcs *bolt, int screen);

void updateEnchantBurst(void *data);
void drawEnchantBurst(void *data);
void stepEnchantFlash(EnchantBurst *effect, EnchantFlash *flash);
void stepEnchantDust(EnchantBurst *effect, EnchantDust *dust);
void drawEnchantFlash(EnchantBurst *effect, EnchantFlash *flash);
void drawEnchantDust(EnchantBurst *effect, EnchantDust *dust);
void renderEnchantFlash(EnchantBurst *effect, EnchantFlash *flash, int screen);
void renderEnchantDust(EnchantBurst *effect, EnchantDust *dust, int screen);
