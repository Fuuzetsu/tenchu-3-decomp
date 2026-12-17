// The input callback can select a new window and animation in advance.
// Keep using the current window's blend through the transition.
#ifdef PLAYER_CHAIN
void stepPlayerChain(Actor *actor)
#else
void stepEnemyChain(Actor *actor)
#endif
{
    int accepting = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 4);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        if (actor->stateFlags & 16) {
            setActorAnchors(actor, 0);
            playActorAnimation(actor, actor->attack.animation, 3);
            actor->stateFlags &= ~16;
        } else if ((actor->stateFlags & 2) || (actor->stateFlags & 0x400000)) {
            setActorAnchors(actor, 135);
            playActorAnimation(actor, actor->attack.animation, 4);
            actor->stateFlags &= ~2;
        } else {
            setActorAnchors(actor, 0);
            playActorAnimation(actor, actor->attack.animation, 0);
        }
        actor->stateFlags = 0x100;
        actor->flags |= 32;
        actor->cameraMode = 0;
        actor->attack.target = 0;
        actor->attack.turn = FLOAT_COMPONENT(0.0f);
        actor->attack.holdTime = 0;
        actor->attack.exitTurn = FLOAT_COMPONENT(0.0f);
        actor->attack.window = actor->attack.nextWindow;
        actor->attack.attackPhase = 0;
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        actor->phaseFrame = 0;
        if (actor->attack.autoAim) {
            actor->flags |= 0x200;
            aimPlayerAttack(actor);
        }
#ifdef PLAYER_CHAIN
        startActorDrop(actor);
#endif
        break;
    default:
        switch (actor->phaseFrame) {
        case 0:
            actor->attack.followup = 0;
            ++actor->phaseFrame;
        case 1:
            if (actor->lighting.frame < 5)
                break;
            ++actor->phaseFrame;
        case 2:
            actor->attack.readInput(actor);
            if (actor->attack.nextWindow &&
#ifdef PLAYER_CHAIN
                !(actor->stateFlags & 0x200) &&
#endif
                actor->lighting.frame >= actor->attack.window->firstFrame) {
                accepting = 1;
                if (isPlayerActor(actor)) {
                    int actions[] = {58, 19, 57};
                    switch (actor->attack.followup) {
#ifdef PLAYER_CHAIN
                    case ChainAction19:
                        finishActorDrop(actor);
                    case ChainAction58: case ChainAction57:
#else
                    case ChainAction58: case ChainAction19: case ChainAction57:
#endif
                        endAttack(actor);
                        updateFallAttachment(actor);
                        setActorAction(actor, actions[actor->attack.followup - ChainAction58]);
                        return;
                    }
                }
                if (actor->attack.followup == ChainContinue) {
                    actor->phase = actor->attack.nextPhase;
                    actor->attack.readInput = actor->attack.nextInput;
                    releaseActorAnchors(actor);
                    playActorAnimation(actor, actor->attack.animation, actor->attack.window->blend);
                    setJointAnchors(actor);
                    if (actor->attack.target) {
                        if (actor->attack.turn < 0)
                            actor->postAction = turnAttackNegative;
                        else
                            actor->postAction = turnAttackPositive;
                    }
                    actor->attack.window = actor->attack.nextWindow;
                    endAttack(actor);
                    updateFallAttachment(actor);
                    actor->effectPhase = 0;
                    actor->attack.attackPhase = 0;
                    actor->phaseFrame = 0;
                    break;
                }
            }
            if (actor->lighting.frame >= actor->attack.window->lastFrame)
                actor->phaseFrame = 3;
        case 3:
#ifdef PLAYER_CHAIN
            switch (stepJumpDrop(actor, 10, 0.2f)) {
            case 1:
                finishActorDrop(actor);
#else
            if (actor->flags & AnimationEnded) {
#endif
                actor->flags &= ~0x220;
                actor->stateFlags &= ~0x100;
                actor->lighting.motionFlags &= ~1;
#ifdef PLAYER_CHAIN
                releaseHorizontalAnchors(actor);
#else
                releaseActorAnchors(actor);
#endif
                resetActorAction(actor, actor->attack.blend, actor->attack.blend);
                if (actor->attack.exitTurn != 0.0f)
                    turnActor(actor, actor->attack.exitTurn);
                endAttack(actor);
                updateFallAttachment(actor);
                return;
#ifdef PLAYER_CHAIN
            case 2:
                setActorAction(actor, 28);
                return;
#endif
            }
        }
    }
    if (isPlayerActor(actor))
        checkAttackContact(actor);
#include "chain_grace.inl"
}
