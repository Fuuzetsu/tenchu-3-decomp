#include "combo.h"
#include "knockdown.h"
#include "attack_target.h"

// These attacks set their initial window before entering the loop.
// A queued command takes priority over another strike in the chain.
void stepGuardChain(Actor *actor)
{
    int accepting = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 4);
        if ((actor->stateFlags & 2) || (actor->stateFlags & 0x400000)) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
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
        actor->attack.exitTurn = FLOAT_COMPONENT(0.0f);
        actor->attack.attackPhase = 0;
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        actor->phaseFrame = 0;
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
            if (actor->attack.nextWindow) {
                if (actor->lighting.frame >= actor->attack.window->firstFrame) {
                    accepting = 1;
                    if (actor->attack.followup) {
                        if (actor->queuedInput) {
                            endAttack(actor);
                            setAttachmentVisibility(&actor->lighting, 1, 0);
                            switch (actor->queuedInput) {
                            case 1: setActorAction(actor, 57); return;
                            case 2: setActorAction(actor, 58); return;
                            case 4: setActorAction(actor, 59); return;
                            case 0x10000: setActorAction(actor, 19); return;
                            case 0x20000: setActorAction(actor, 20); return;
                            case 0x40000: setActorAction(actor, 21); return;
                            case 0x80000: setActorAction(actor, 22); return;
                            }
                        }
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
                        setAttachmentVisibility(&actor->lighting, 1, 0);
                        actor->effectPhase = 0;
                        actor->attack.attackPhase = 0;
                        actor->phaseFrame = 0;
                        break;
                    }
                }
                if (actor->lighting.frame >= actor->attack.window->lastFrame)
                    actor->phaseFrame = 3;
            }
        case 3:
            if (actor->flags & AnimationEnded) {
                actor->flags &= ~0x220;
                actor->stateFlags &= ~0x100;
                actor->lighting.motionFlags &= ~1;
                releaseActorAnchors(actor);
                playActorAnimation(actor, 0, actor->attack.blend);
                setActorAction(actor, 0);
                if (actor->attack.exitTurn != 0.0f)
                    turnActor(actor, actor->attack.exitTurn);
                endAttack(actor);
                setAttachmentVisibility(&actor->lighting, 1, 0);
                return;
            }
        }
    }
    if (actor->attack.autoAim)
        approachEnemyHeading(actor, 1.3962635f);
#include "chain_grace.inl"
}
