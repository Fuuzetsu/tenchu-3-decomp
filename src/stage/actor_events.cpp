#include "actor_events.h"
#include "audio.h"
#include "camera_control.h"
#include "linkage.h"
#include "model_channel.h"
#include "screen.h"
#include "settings.h"
#include "stealth.h"

DATA_SECTION short modelSounds[7][4] = {
    {3, 4, 5, 5}, {57, 61, 62, 57}, {58, 60, 58, 60}, {59, 59, 59, 59},
    {63, 63, 63, 63}, {57, 58, 60, 60}, {3565, 3566, 3565, 3566}
};
DATA_SECTION short *soundGroups[7] = {
    modelSounds[0], modelSounds[1], modelSounds[2], modelSounds[3],
    modelSounds[4], modelSounds[5], modelSounds[6]
};

int selectModelSound(Actor *actor, int index)
{
    int sound;
    if (actor->lighting.modelId == 43 || actor->lighting.modelId == 54)
        sound = modelSounds[6][index];
    else
        sound = modelSounds[0][index];
    return sound;
}

int chooseModelSound(Actor *actor, int common, int alternate)
{
    return actor->lighting.modelId != 43 && actor->lighting.modelId != 54 ? common : alternate;
}

int playFrameEvents(Actor *actor, ActorFrameEvent *events)
{
    if (actor->flags & AnimationBlending) {
        actor->eventIndex = 0;
        return 0;
    }
    events += actor->eventIndex;
    if (events->frame == -1) {
        actor->eventIndex = 0;
        return 0;
    }

    // Events are ordered. A step of two animation frames can hit both.
    while (actor->lighting.frame == events->frame || actor->lighting.frame - 1 == events->frame) {
        switch (events->type) {
        case FrameSound:
            if (actor->category >= 9000 && actor->category <= 9200)
                playEffect(events->value, 0);
            else
                playActorSound(events->value, actor);
            break;
        case FrameRandomSound: {
            short *sounds = soundGroups[events->value];
            if (actor->category >= 9000 && actor->category <= 9200)
                playEffect(sounds[randomInt() & 3], 0);
            else if (!events->value)
                playActorSound(selectModelSound(actor, randomInt() & 3), actor);
            else
                playActorSound(sounds[randomInt() & 3], actor);
            break;
        }
        case FrameFootstep:
            playFootstep(actor, events->value);
            break;
        case FrameGlobalSound:
            playEffect(events->value, 0);
            break;
        case FrameVoice:
            playActorVoice(actor, events->value);
            break;
        case FrameEffect:
            applyFrameEffect(actor, events->value, events->param);
            break;
        case FramePlayEyes:
            playModelChannel(&actor->lighting, Eyes, events->value, events->param);
            break;
        case FramePlayMouth:
            playModelChannel(&actor->lighting, Mouth, events->value, events->param);
            break;
        case FrameBlendEyes:
            blendModelChannel(&actor->lighting, Eyes, events->value, (float)events->param);
            break;
        case FrameBlendMouth:
            blendModelChannel(&actor->lighting, Mouth, events->value, (float)events->param);
            break;
        case FrameBlendRightHand:
            blendModelChannel(&actor->lighting, RightHand, events->value, (float)events->param);
            break;
        case FrameBlendLeftHand:
            blendModelChannel(&actor->lighting, LeftHand, events->value, (float)events->param);
            break;
        case FrameVisibility:
            setAttachmentVisibility(&actor->lighting, events->value, events->param);
            break;
        case FrameDamage:
            actor->damage = (float)events->value;
            actor->impactTime = events->param;
            break;
        case FrameBeginAttack:
            beginAttack(actor, actor->damage, events->value, events->param, actor->impactTime);
            break;
        case FrameEndAttack:
            endAttack(actor);
            break;
        case FrameShake:
            shakeCamera(-1, events->value, events->param, &actor->stagePosition);
            break;
        case FrameCallback:
            ((ActorAction)(unsigned long)events->value)(actor);
            break;
        case FrameParamCallback:
            ((ActorParamAction)(unsigned long)events->value)(actor, &events->param);
            break;
        case FrameJointEffect:
            startJointDischarge(actor, (float)events->value);
            break;
        case FrameBreakApart: {
            if (actor->lighting.modelId == 54)
                break;
            unsigned roll = randomBelow(100);
            if (roll >= events->value)
                breakModelApart(&actor->lighting);
            break;
        }
        case FrameUnpair:
            unpairActors(actor);
            break;
        case FrameVibrate:
            if (isPlayerActor(actor))
                vibrate(actor->playerIndex, 1, events->value, events->param);
            break;
        case FrameSubjectVibrate:
            if (!actor->shotSubject)
                break;
            if (isPlayerActor(actor->shotSubject))
                vibrate(actor->shotSubject->playerIndex, 1, events->value, events->param);
            break;
        case FrameOriginalVibrate:
            if (!actor->original)
                break;
            if (isPlayerActor(actor->original))
                vibrate(actor->original->playerIndex, 1, events->value, events->param);
            break;
        case FrameEnterEvent:
            actor->flags |= ActorInEvent;
            break;
        case FrameLeaveEvent:
            actor->flags &= ~ActorInEvent;
            break;
        case FrameCutEffect: {
            Vec4 axis = {0.0f, 0.0f, 0.0f, 1.0f};
            Actor *subject = 0;
            if (!actor->shotSubject)
                break;
            subject = actor->shotSubject;
            switch (events->param >> 16) {
            case 0:
                subtractVector(&axis, &actor->position, &actor->shotSubject->position);
                break;
            case 1:
                axis.y = -1.0f;
                break;
            case 2:
                axis.x = -1.0f;
                break;
            case 3:
                axis.x = 1.0f;
                break;
            case 4:
                axis.z = -1.0f;
                break;
            case 5:
                axis.z = 1.0f;
                break;
            }
            createCutEffect(subject, &subject->lighting, events->value, &axis, events->param & 0xffff);
            break;
        }
        case FrameHealTarget:
            if (actor->shotTarget)
                healAttacker(actor->shotTarget, (float)events->value);
            break;
        case FrameModelEffect:
            switch (actor->lighting.modelId) {
            case 16:
            case 17:
                setModelEffect(&actor->lighting, events->value, events->param);
                break;
            }
            break;
        case FrameBeginGuard:
            beginGuard(actor);
            break;
        case FrameEndGuard:
            endGuard(actor);
            break;
        case FrameNegative:
            startNegative(actor, events->value, events->param);
            break;
        case FrameStopNegative:
            stopNegative(actor->playerIndex == 1 ? 1 : 0);
            break;
        case FrameHeart:
            createHeart(actor, events->value, (float)events->param);
            break;
        case FrameModelSound:
            playActorSound(selectModelSound(actor, events->value), actor);
            break;
        case FrameChooseSound:
            playActorSound(chooseModelSound(actor, events->value, events->param), actor);
            break;
        case FrameSetFlags:
            actor->flags |= events->value;
            break;
        case FrameClearFlags:
            actor->flags &= ~events->value;
            break;
        case FrameXRay:
            createXRay(events->value);
            break;
        case FrameCamera:
            actor->cameraMode = events->value;
            actor->shotId = events->param;
            break;
        case FrameSetState:
            actor->stateFlags |= events->value;
            break;
        case FrameClearState:
            actor->stateFlags &= ~events->value;
            break;
        case FrameChange:
            actor->changeFlags |= 0x20;
            break;
        case FrameSubjectVoice:
            if (actor->shotSubject)
                playActorVoice(actor->shotSubject, events->value);
            break;
        case FrameMaterialEffect: {
            Vec4 point = {0.0f, 0.0f, 0.0f, 1.0f};
            if (events->value != 999) {
                jointPosition(&point, &actor->lighting, events->value);
                spawnMaterialEffect(actor, &point);
            } else {
                spawnMaterialEffect(actor, &actor->position);
            }
            break;
        }
        case FramePoem:
            if (!releaseLanguage && !(gameFlags & SplitScreen))
                createPoem();
            break;
        }
        ++actor->eventIndex;
        ++events;
    }
    return 1;
}
