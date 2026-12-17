#include "combo.h"
#include "actor_fall.h"
#include "attack_target.h"
#include "enemy.h"

#define PLAYER_CHAIN
#include "attack_chain.inl"
#undef PLAYER_CHAIN
#include "attack_chain.inl"

void stepAttackChain(Actor *actor)
{
    if (isPlayerActor(actor))
        stepPlayerChain(actor);
    else
        stepEnemyChain(actor);
}
