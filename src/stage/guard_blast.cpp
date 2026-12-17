#include "attack_body.h"
#include "body_list.h"
#include "enemy_behavior.h"
#include "explosion.h"
#include "guard_defeat.h"
#include "replay_effects.h"
#include "wind.h"

void updateGuardBlast(void *data)
{
    AttackPulse *blast = 0;
    blast = (AttackPulse *)data;
    if (stageSignals & 1 || blast->phase >= 4) {
        unregisterActor(blast);
        destroyTask((Task *)data);
        return;
    }
    switch (blast->phase) {
    case 0:
        ++blast->phase;
    case 1:
        if (blast->timer++ < 10)
            break;
        ++blast->phase;
    case 2:
        unregisterActor(blast);
    case 3:
        ++blast->phase;
    }
}

void createLargeGuardBlast(Actor *actor)
{
    AttackPulse *blast = 0;
    blast = (AttackPulse *)createTask(updateGuardBlast, 0x2454, sizeof(AttackPulse), "SHOT");
    if (blast) {
        initBody(blast, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        jointPosition(&blast->position, &actor->lighting, 0);
        movePointForward(&blast->position, actor->lighting.rotation.y, 50.0f);
        initAttackBody(blast, actor, 100, 300, 0, 0xc90090, 3);
        blast->owner = 0;
        blast->flags9a = 0;
        assignActorSerial(blast);
        blast->direction.x = blast->direction.y = blast->direction.z = 0;
        blast->direction.w = 1;
        blast->speed = 0;
        blast->phase = 0;
        blast->distance = 0;
        blast->timer = 0;
        blast->hit = 0;
        registerActor(blast);
        createFireBurst(&blast->position);
        startExplosion(&blast->position);
        createGust(&blast->position, 10, 60, 10);
        playActorSound(28, blast);
    }
}

void createGuardBlast(Actor *actor)
{
    AttackPulse *blast = 0;
    blast = (AttackPulse *)createTask(updateGuardBlast, 0x2454, sizeof(AttackPulse), "SHOT");
    if (blast) {
        initBody(blast, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        if (actor->lighting.modelId == 43) {
            jointPosition(&blast->position, &actor->lighting, 0);
            movePointForward(&blast->position, actor->lighting.rotation.y, 25.0f);
        } else {
            jointPosition(&blast->position, &actor->lighting, 6);
        }
        initAttackBody(blast, actor, 50, 35, 0, 0xc90090, 3);
        blast->owner = 0;
        blast->flags9a = 0;
        assignActorSerial(blast);
        blast->direction.x = blast->direction.y = blast->direction.z = 0;
        blast->direction.w = 1;
        blast->speed = 0;
        blast->phase = 0;
        blast->distance = 0;
        blast->timer = 0;
        blast->hit = 0;
        registerActor(blast);
        createFireBurst(&blast->position);
        startExplosion(&blast->position);
        createGust(&blast->position, 10, 60, 10);
        playActorSound(28, blast);
    }
}
