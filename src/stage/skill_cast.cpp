#include "skill_effects.h"
#include "send_effect.h"

Task *createRfsCharge(ModelLighting *model)
{
    RfsCharge *charge;
    int i;
    RECORD_MODEL_EFFECT(42, model);
    charge = (RfsCharge *)createTask(updateRfsCharge, 23000, sizeof(RfsCharge), "RFSch");
    if (charge) {
        charge->alternate = drawRfsCharge;
        charge->group = 3;
        charge->model = model;
        for (i = 0; i < 10; ++i)
            charge->phase[i] = 0;
        charge->life = 120;
        charge->frame = 0;
    }
    return charge;
}

Task *createRfsDash(ModelLighting *model)
{
    RfsDash *dash;
    RECORD_MODEL_EFFECT(41, model);
    dash = (RfsDash *)createTask(updateRfsDash, 23000, sizeof(RfsDash), "RFSda");
    if (dash) {
        dash->alternate = drawRfsDash;
        dash->group = 3;
        dash->model = model;
        dash->life = 30;
        dash->phase = 0;
    }
    return dash;
}

#define PRAYER createRfsPrayer
#define UPDATE emptyTask
#define GLYPHS createRfsGlyphs
#define CODE 43
#define LABEL "RFSpr"
#include "skill_cast.inl"

#define PRAYER createAfsPrayer
#define UPDATE updateAfsPrayer
#define GLYPHS createAfsGlyphs
#define CODE 44
#define LABEL "AFSpr"
#include "skill_cast.inl"
