#include "attack_body.h"
#include "body_list.h"
#include "ectoplasm.h"
#include "em09_actions.h"
#include "enemy_behavior.h"
#include "screen.h"
#include "siki_trail.h"

void em09Cast(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        releaseActorAnchors(actor);
        setJointAnchors(actor);
        playActorAnimation(actor, 119, 8);
        ++actor->phase;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        releaseActorAnchors(actor);
        setJointAnchors(actor);
        playActorAnimation(actor, 120, 8);
        ++actor->phase;
    case 2:
        if (actor->lighting.frame > 10) {
            createEm09Cloud(actor);
            ++actor->phase;
        }
    case 3:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        releaseActorAnchors(actor);
        finishActorAction(actor, 50);
    }
}

void em09Trail(Actor *actor)
{
    Vec4 joint, delta;
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        zeroVector(&actor->attack.trailGoal);
        jointPosition(&joint, &actor->lighting, 4);
        delta.x = -sine(actor->lighting.rotation.y) * 400;
        delta.y = FLOAT_COMPONENT(0.0f);
        delta.z = -cosine(actor->lighting.rotation.y) * 400;
        addDisplacement(&actor->attack.trailGoal, &delta, &joint);
        initBody(&actor->attackBody, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        copyVector(&actor->attackBody.position, &joint);
        actor->attackBody.owner = actor;
        actor->attackBody.category = 13000;
        actor->attackBody.bodyType = 0;
        actor->attackBody.shape = 3;
        actor->attackBody.flags9a = 1;
        actor->attackBody.damageFlags = 0;
        actor->attackBody.collisionFlags = 5;
        actor->attackBody.damage = 10;
        actor->attackBody.radius = 30;
        actor->attackBody.height = 0;
        assignActorSerial(&actor->attackBody);
        playActorAnimation(actor, 116, 8);
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->enemyEffects[3] = createSikiTrail(&actor->lighting, 4, &actor->attack.trailGoal);
        playActorAnimation(actor, 117, 8);
        ++actor->phase;
    case 2:
        registerActor(&actor->attackBody);
        ++actor->phase;
    case 3:
        copyVector(&actor->attackBody.position,
                   &((SikiTrail *)actor->enemyEffects[3])->point[actor->attack.timer & 7]);
        if (++actor->attack.timer < 60)
            break;
        if (actor->enemyEffects[3]) {
            retractSikiTrail((SikiTrail *)actor->enemyEffects[3]);
            actor->enemyEffects[3] = 0;
            unregisterActor(&actor->attackBody);
        }
        playActorAnimation(actor, 118, 8);
        ++actor->phase;
    case 4:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        finishActorAction(actor, 52);
    }
}

void createEm09Cloud(Actor *actor)
{
    AttackPulse *cloud = 0;
    cloud = (AttackPulse *)createTask(updateEm09Cloud, 9300, sizeof(AttackPulse), "SHOT");
    if (cloud) {
        initBody(cloud, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        jointPosition(&cloud->position, &actor->lighting, 0);
        initAttackBody(cloud, actor, 0, 55, 0, 0x8f0020, 3);
        assignActorSerial(cloud);
        cloud->direction.x = cloud->direction.y = cloud->direction.z = 0;
        cloud->direction.w = 1;
        cloud->speed = 1;
        cloud->phase = 0;
        cloud->distance = 0;
        cloud->timer = 0;
        cloud->hit = 0;
        registerActor(cloud);
    }
}

void updateEm09Cloud(void *task)
{
    AttackPulse *cloud = 0;
    cloud = (AttackPulse *)task;
    if ((stageSignals & EndStage) || cloud->phase >= 4) {
        unregisterActor(cloud);
        destroyTask((Task *)task);
        return;
    }
    switch (cloud->phase) {
    case 0:
        createEctoplasm(&cloud->position, 0, gameFlags & Timing50Hz ? 70 : 80);
        ++cloud->phase;
    case 1:
        if (cloud->timer++ < (gameFlags & Timing50Hz ? 50 : 60))
            break;
        ++cloud->phase;
    case 2:
        unregisterActor(cloud);
    case 3:
        ++cloud->phase;
        return;
    }
    ++cloud->serial;
}
