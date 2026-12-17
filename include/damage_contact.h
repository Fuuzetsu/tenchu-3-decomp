#pragma once

#include "stage.h"

enum ContactReaction { ActorAttack, NormalDamage, SpecialReaction, IgnoreContact };
enum ItemResistance { TakesItemDamage, ImmuneToItemDamage, RejectItem };

struct BlastContact : CollisionBody {
    Vec4 *origin, *end, *direction;
    ModelLighting *model;
    float range, travel;
    unsigned short flags;
    short phase, timer, bursts;
};

struct TrapContact : CollisionBody {
    ModelLighting lighting;
    short phase;
    unsigned short flags;
};

float adjustItemDamage(Actor *actor, float amount);
int launchesOnBlast(Actor *actor, float damage);
int itemResistance(Actor *actor);
int resistsBarrier(Actor *actor);
int checkSpecialContact(Actor *actor, CollisionBody *source);

// Results of the model-specific checks, before the action is installed.
enum DamageReaction {
    NoReaction = -1, Flinch = 0, Defeat = 1, RepeatedHit = 2, ProneHit = 3,
    Launch = 4, KnockBack = 5, RepeatKnockBack = 6, ResumeKnockBack = 9, WallImpact = 10,
    PairedAttack = 11, FireHit = 12, TimedHit = 13, BarrierHit = 14,
    SpinHit = 15, DropHit = 16, PairedVictim = 17, PairedFinish = 18, EffectsOnly = 19
};

float protectedDamage(Actor *actor, CollisionBody *source);
void stepHitRecoil(Actor *actor);
int simpleDamage(Actor *actor, CollisionBody *source);
int bs11Damage(Actor *actor, CollisionBody *source);
int em15Damage(Actor *actor, CollisionBody *source);
int bs03Damage(Actor *actor, CollisionBody *source);
int em12Damage(Actor *actor, CollisionBody *source);
int em22Damage(Actor *actor, CollisionBody *source);
int enemyDamage(Actor *actor, CollisionBody *source);
int em05Damage(Actor *actor, CollisionBody *source);
int em06Damage(Actor *actor, CollisionBody *source);
int playerDamage(Actor *actor, CollisionBody *source);
int selectDamageReaction(Actor *actor, CollisionBody *source);

int startPairedScene(Actor *attacker, Actor *target);
Task *startBreathHitEffect(ModelLighting *model, short duration);
