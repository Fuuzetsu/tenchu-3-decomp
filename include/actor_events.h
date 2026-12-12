#pragma once

#include "stage.h"

enum ActorEventType {
    FrameSound = 1, FrameRandomSound, FrameFootstep, FrameGlobalSound,
    FrameVoice, FrameEffect, FramePlayEyes, FramePlayMouth,
    FrameBlendEyes, FrameBlendMouth, FrameBlendRightHand, FrameBlendLeftHand,
    FrameVisibility, FrameDamage, FrameBeginAttack, FrameEndAttack,
    FrameShake, FrameCallback, FrameParamCallback, FrameJointEffect,
    FrameBreakApart, FrameUnpair, FrameVibrate, FrameSubjectVibrate,
    FrameOriginalVibrate, FrameEnterEvent, FrameLeaveEvent, FrameCutEffect,
    FrameHealTarget, FrameModelEffect, FrameBeginGuard, FrameEndGuard,
    FrameNegative, FrameStopNegative, FrameHeart, FrameModelSound,
    FrameChooseSound, FrameSetFlags, FrameClearFlags, FrameXRay,
    FrameCamera, FrameMaterialEffect, FrameSetState, FrameClearState,
    FrameChange, FrameSubjectVoice, FramePoem,
    FrameEnd = 0xffff
};

struct ActorFrameEvent {
    short frame;
    unsigned short type;
    unsigned value, param;
};

typedef void (*ActorParamAction)(Actor *actor, unsigned *param);

extern short modelSounds[7][4];
extern short *soundGroups[7];
int selectModelSound(Actor *actor, int index);
int chooseModelSound(Actor *actor, int common, int alternate);
void playActorSound(unsigned short sound, CollisionBody *actor);
void playFootstep(Actor *actor, int step);
void playActorVoice(Actor *actor, int voice);
void applyFrameEffect(Actor *actor, unsigned short effect, unsigned short value);
void startJointDischarge(Actor *actor, float scale);
void breakModelApart(ModelLighting *model);
void createCutEffect(Actor *actor, ModelLighting *model, unsigned short joint, const Vec4 *direction, short flags);
void setModelEffect(ModelLighting *model, short first, short second);
Task *createHeart(Actor *actor, int joint, float duration);
Task *createXRay(short type);
void spawnMaterialEffect(Actor *actor, const Vec4 *position);
Task *createPoem();

struct CutRequest {
    Vec4 position;
    Vec4 unknown10, unknown20;
    ModelLighting *model;
    unsigned unknown34;
    unsigned short joint;
    short flags;
    Actor *actor;
};

extern CutRequest cutRequest;
int requestCut(const CutRequest *request);
