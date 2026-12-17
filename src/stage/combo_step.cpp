#include "actor_contact.h"
#include "combo.h"

#define PLAYER_COMBO
#include "combo_step.inl"
#undef PLAYER_COMBO
#include "combo_step.inl"

void stepCombo(Actor *actor)
{
    if (isPlayerActor(actor))
        stepPlayerCombo(actor);
    else
        stepEnemyCombo(actor);
}
