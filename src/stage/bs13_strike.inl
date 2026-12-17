// Both attacks turn for the second swing. A playable BS19 keeps
// the direction chosen by the player.
#ifdef BS19_STRIKE
void bs19Attack59(Actor *actor)
#else
void bs13Combo(Actor *actor)
#endif
{
    int clip;
    switch (actor->phase) {
    case 0:
#ifndef BS19_STRIKE
        actor->stateFlags = 0x100;
#endif
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        clip = 117;
        actor->slideSpeed = 8;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, clip, 5);
        actor->attack.holdTime = 0;
        ++actor->phase;
        break;
    case 1:
        endAttack(actor);
        ++actor->phase;
        break;
    case 2:
        playBs13Events(actor);
        if (actor->animation == 118 && actor->lighting.frame <= 10) {
            DECELERATE_STRIKE();
        }
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            if (actor->animation == 117) {
                actor->attack.holdTime = 0;
                setActorAnchors(actor, 0);
                playActorAnimation(actor, 118, 0);
#ifdef BS19_STRIKE
                if (!isPlayerActor(actor))
#endif
                    actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
            } else {
                RESTORE_WEAPON();
            }
        }
    }
}
