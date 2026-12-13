#include "stealth.h"

void unpairActors(Actor *actor)
{
    if (actor->partner) {
        actor->partner->partner = 0;
        actor->partner = 0;
    }
}

void pairActors(Actor *attacker, Actor *victim)
{
    unpairActors(attacker);
    attacker->partner = victim;
    attacker->pairedAction = attacker->action;
    attacker->shotTarget = attacker;
    attacker->shotSubject = victim;
    attacker->changeFlags |= 16;
    victim->partner = attacker;
    victim->pairedAction = victim->action;
    victim->shotTarget = attacker;
    victim->shotSubject = victim;
    victim->changeFlags |= 16;
}
