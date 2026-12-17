// The NPC00 profile handles the same basic actions with a smaller
// input set and different clips for entering and leaving alarm.
#ifdef NPC00
#define WALK walkNpc00
#define RUN runNpc00
#define GESTURE tryNpc00Alarm
#define PATROL tryNpc00Patrol
#define ESCAPE tryNpc00Escape
#define IDLE idleNpc00
#define ALARM alarmedNpc00
#define CALM_CLIP 10
#define ALARM_CLIP 9
#else
#define WALK walkCivilian
#define RUN runCivilian
#define GESTURE tryCivilianGesture
#define PATROL tryCivilianPatrol
#define ESCAPE tryCivilianEscape
#define IDLE idleCivilian
#define ALARM alarmedCivilian
#define CALM_CLIP 1
#define ALARM_CLIP 176
#endif

void WALK(Actor *actor)
{
#ifndef NPC00
    unsigned required;
#endif
    switch (actor->phase) {
    case 0:
        if (actor->combatFlags & CivilianAlarmed) {
            playActorAnimation(actor, 2, 8);
            actor->walk.speed = actor->type->walkSpeed * 0.66f;
        } else {
            playActorAnimation(actor, 13, 8);
            actor->walk.speed = actor->type->walkSpeed;
        }
        actor->walk.turn = actor->type->turnRate * 0.8f;
        actor->flags &= ~AnchorsSet;
        ++actor->phase;
    case 1:
        actor->combatFlags &= ~ChangingMovement;
        if (actor->combatFlags & CivilianAlarmed) {
            if (tryCivilianRecovery(actor))
                break;
        } else {
            if (GESTURE(actor))
                break;
        }
#ifdef NPC00
        if (!(actor->buttons & Up)) {
            finishActorAction(actor, 67);
            actor->combatFlags |= ChangingMovement;
            break;
        }
#else
        if (tryDirectionalJump(actor)) {
            actor->combatFlags |= ChangingMovement;
            break;
        }
        if (actor->combatFlags & CivilianAlarmed)
            required = Up | BlackButton;
        else
            required = Up;
        if ((actor->buttons & required) != required) {
            if (required & BlackButton)
                setActorAction(actor, 5);
            else {
                finishActorAction(actor, 67);
                actor->combatFlags |= ChangingMovement;
            }
            break;
        }
#endif
        addActorMovement(actor, actor->lighting.rotation.y, actor->walk.speed);
        if (actor->buttons & Left)
            turnActor(actor, -actor->walk.turn);
        else if (actor->buttons & Right)
            turnActor(actor, actor->walk.turn);
        playFrameEvents(actor, actor->type->eventLists[actor->action == 2 ? 2 : 0]);
    }
}

void RUN(Actor *actor)
{
    float scale;
    switch (actor->phase) {
    case 0:
        actor->flags &= ~AnchorsSet;
#ifdef NPC00
        actor->cameraMode = 2;
        playActorAnimation(actor, 6, 8);
#else
        if (actor->combatFlags & CivilianAlarmed)
            playActorAnimation(actor, 6, 8);
        else
            playActorAnimation(actor, 7, 8);
#endif
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->type->eventLists[1]);
        if (!(actor->buttons & Up)) {
            finishActorAction(actor, 29);
            break;
        }
        scale = 1.0f;
        addActorMovement(actor, actor->lighting.rotation.y, actor->type->runSpeed * scale);
        if (actor->buttons & Left)
            turnActor(actor, -actor->type->turnRate);
        else if (actor->buttons & Right)
            turnActor(actor, actor->type->turnRate);
    }
}

void IDLE(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 0);
        actor->combatFlags |= CivilianTransition;
        resetActionState(actor);
        actor->stateFlags = 0;
        ++actor->phase;
    case 1:
        if (actor->combatFlags & CivilianAlarmed) {
            playModelChannel(&actor->lighting, 0, 0, 1);
            playActorAnimation(actor, CALM_CLIP, 10);
            actor->phase = 5;
            break;
        }
        ++actor->phase;
    case 2:
        if (actor->flags & AnimationBlending)
            break;
        actor->combatFlags &= ~CivilianTransition;
        ++actor->phase;
    case 3:
        if (GESTURE(actor))
            break;
        if (PATROL(actor))
            actor->combatFlags |= ChangingMovement;
        break;
    case 4:
        if (GESTURE(actor))
            break;
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 12, 8);
            playModelChannel(&actor->lighting, 0, 0, 1);
            playModelChannel(&actor->lighting, 1, 2, 1);
            actor->phase = 2;
        }
        break;
    case 5:
        ++actor->phase;
    case 6:
        if (actor->flags & AnimationEnded) {
            actor->combatFlags &= ~CivilianAlarmed;
            playActorAnimation(actor, 12, 10);
            actor->phase = 2;
        }
    }
}

void ALARM(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 0);
        actor->combatFlags |= CivilianTransition;
        resetActionState(actor);
        actor->stateFlags = 0;
        ++actor->phase;
    case 1:
        if (!(actor->combatFlags & CivilianAlarmed)) {
            actor->combatFlags |= CivilianAlarmed;
            playModelChannel(&actor->lighting, 0, 1, 1);
            setActorAnchors(actor, 0);
            playActorAnimation(actor, ALARM_CLIP, 8);
            actor->phase = 5;
            break;
        }
        ++actor->phase;
    case 2:
        if (actor->flags & AnimationBlending)
            break;
        actor->combatFlags &= ~CivilianTransition;
        ++actor->phase;
    case 3:
        if (tryCivilianRecovery(actor))
            break;
        if (ESCAPE(actor))
            actor->combatFlags |= ChangingMovement;
        break;
    case 4:
        if (tryCivilianRecovery(actor))
            break;
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            playActorAnimation(actor, 0, 8);
            playModelChannel(&actor->lighting, 1, 2, 1);
            actor->phase = 2;
        }
        break;
    case 5:
        ++actor->phase;
    case 6:
        approachEnemyHeading(actor, 3.1415927f);
        if (actor->flags & AnimationEnded) {
            releaseActorAnchors(actor);
            playActorAnimation(actor, 0, 10);
            actor->phase = 2;
        }
        break;

    // Clip 173 begins a separate reaction with a variable hold time.
    case 20:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 174, 0);
            actor->behaviorTimer = randomBelow(360) + 240;
            ++actor->phase;
        }
        break;
    case 21:
        if (actor->behaviorTimer-- > 0)
            break;
        playActorAnimation(actor, 175, 8);
        ++actor->phase;
        break;
    case 22:
        if ((actor->flags & AnimationEnded) && (actor->flags & AnchorsSet)) {
            releaseActorAnchors(actor);
            playActorAnimation(actor, 0, 10);
            actor->phase = 2;
        }
    }
}

#undef WALK
#undef RUN
#undef GESTURE
#undef PATROL
#undef ESCAPE
#undef IDLE
#undef ALARM
#undef CALM_CLIP
#undef ALARM_CLIP
