#pragma once

#include "replay_effects.h"

struct ChargeMotes {
    Vec4 position[20];
    float distance[20], angle[20], unused[20];
    Vec4 rotation[20];
    float size[20];
    unsigned char alpha[20];
    short phase[20];
};

struct ChargeRings {
    float radius, angle[8], spin[8];
    short frame, phase;
};

struct Charge : Task {
    short player;
    ModelLighting *model;
    Vec4 center;
    short age, remaining;
    ChargeMotes motes;
    ChargeRings rings;
};

extern short chargeReleased[2];
int leftChargeAction(Actor *actor);
void releaseCharge(int player);
void updateCharge(void *data);
void drawCharge(void *data);
void updateChargeMotes(Charge *charge, ChargeMotes *motes);
void updateChargeRings(Charge *charge, ChargeRings *rings);
void drawChargeMotes(Charge *charge, ChargeMotes *motes);
void drawChargeRings(Charge *charge, ChargeRings *rings);
void renderChargeMotes(Charge *charge, ChargeMotes *motes, int screen);
void renderChargeRings(Charge *charge, ChargeRings *rings, int screen);

extern ActorFrameEvent tesshuQuickStrike[], tesshuChargedStrike[], tesshuFullStrike[];
void tesshuChargeAction(Actor *actor);
