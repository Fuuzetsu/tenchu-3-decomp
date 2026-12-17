#include "charge.h"
#include "effect_surface.h"
#include "lighting.h"
#include "linkage.h"
#include "screen.h"
#include "send_effect.h"

DATA_SECTION short chargeReleased[2] = {};

int leftChargeAction(Actor *actor)
{
    int done = 0;
    if (actor)
        done = actor->action != 57;
    return done;
}

void releaseCharge(int player)
{
    chargeReleased[player] = 1;
}

Task *createCharge(int player)
{
    Charge *current;
    Vec4 color;
    int i;
    RECORD_MODEL_EFFECT(8, &playerActors[player]->lighting);
    current = (Charge *)createTask(updateCharge, 23000, sizeof(Charge), "Charg");
    if (current) {
        current->alternate = drawCharge;
        current->group = 17;
        current->player = (short)player;
        current->model = &playerActors[player]->lighting;
        current->age = 0;
        current->remaining = 20;
        chargeReleased[player] = 0;
        for (i = 0; i < 20; ++i) {
            current->motes.angle[i] = 0;
            setOrigin(&current->motes.rotation[i]);
            current->motes.phase[i] = 0;
        }
        for (i = 0; i < 8; ++i) {
            current->rings.angle[i] = 0;
            current->rings.spin[i] = 0;
        }
        current->rings.phase = 0;
    }
    // The task does not sample the joint until its first update.
    color.x = 0.5f;
    color.y = 0.5f;
    color.z = 1;
    color.w = 1;
    addDynamicLight(&current->center, &color, 100, 1, 0);
    return current;
}

void updateCharge(void *data)
{
    Charge *current = (Charge *)data;
    Vec4 color;
    if ((stageSignals & EndStage) || !current->remaining || current->age >= 300) {
        destroyTask((Task *)data);
        return;
    }
    jointPosition(&current->center, current->model, 4);
    updateChargeMotes(current, &current->motes);
    updateChargeRings(current, &current->rings);
    ++current->age;
    if (chargeReleased[current->player] && current->remaining)
        --current->remaining;
    if (current->remaining > 10) {
        color.x = 1;
        color.y = 1;
        color.z = 1.2f;
        color.w = 1;
        addDynamicLight(&current->center, &color, 100, 1, 0);
    }
    if (leftChargeAction(playerActors[current->player]))
        chargeReleased[current->player] = 1;
}

void drawCharge(void *data)
{
    Charge *current = (Charge *)data;
    drawChargeMotes(current, &current->motes);
    drawChargeRings(current, &current->rings);
}

#define PLACE_MOTE() \
    offset.x = sine(motes->angle[i]) * motes->distance[i]; \
    offset.y = 0; \
    offset.z = cosine(motes->angle[i]) * motes->distance[i]; \
    offset.w = 0; \
    orientEffectPoint(&motes->position[i], &charge->center, &offset, &motes->rotation[i])

void updateChargeMotes(Charge *charge, ChargeMotes *motes)
{
    int i;
    Vec4 offset;
    for (i = 0; i < 20; ++i) {
        switch (motes->phase[i]) {
        case 0:
            motes->distance[i] = randomUnit() * 30 + 30;
            motes->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            motes->rotation[i].x = (randomUnit() + -0.5f) * 6.2831855f;
            motes->rotation[i].y = (randomUnit() + -0.5f) * 6.2831855f;
            motes->rotation[i].z = (randomUnit() + -0.5f) * 6.2831855f;
            motes->rotation[i].w = 0;
            PLACE_MOTE();
            motes->size[i] = randomUnit() * 2 + 2;
            motes->alpha[i] = 0;
            ++motes->phase[i];
            break;
        case 1:
            if (chargeReleased[charge->player])
                motes->distance[i] = 3;
            else if (motes->distance[i] >= 2)
                motes->distance[i] -= 2;
            else
                motes->phase[i] = 0;
            PLACE_MOTE();
            if (motes->alpha[i] < 128)
                motes->alpha[i] += 5;
        }
    }
    drawChargeMotes(charge, motes);
}

void updateChargeRings(Charge *charge, ChargeRings *rings)
{
    int i;
    switch (rings->phase) {
    case 0:
        for (i = 0; i < 8; ++i) {
            rings->angle[i] = wrapAngle((randomUnit() + -0.5f) * 6.2831855f);
            if (i % 2)
                rings->spin[i] = 1;
            else
                rings->spin[i] = -1;
        }
        rings->frame = 0;
        rings->radius = charge->age * 0.2f + (rings->frame - 4) * 0.8f;
        ++rings->phase;
        break;
    case 1:
        for (i = 0; i < 8; ++i)
            rings->angle[i] = wrapAngle(rings->angle[i] + rings->spin[i]);
        ++rings->frame;
        if (rings->frame >= 8)
            rings->frame -= 8;
        rings->radius = charge->age * 0.2f + (rings->frame - 4) * 0.8f;
    }
    drawChargeRings(charge, rings);
}
