#include "actor_events.h"
#include "body_list.h"
#include "model_draw.h"
#include "stage_props.h"

void updateBreakable(void *task)
{
    struct {
        PropDust *dust;
        PropChips *chips;
        PropShake *shake;
        unsigned *pieces;
        unsigned count;
        int slot;
        unsigned i;
        BreakableProp *prop;
    } s;
    s.prop = (BreakableProp *)task;
    if (!collisionData) {
        s.prop->update = releaseBreakable;
        s.prop->alternate = 0;
        return;
    }
    if (s.prop->cooldown > 0)
        --s.prop->cooldown;
    if (s.prop->source) {
        s.prop->source = 0;
        if (s.prop->contactType && !s.prop->cooldown) {
            --s.prop->durability;
            s.prop->contactType = 0;
            s.prop->cooldown = 30;
            if (!s.prop->durability) {
                unregisterSecondaryBody(s.prop);
                s.prop->geometry->flags |= GroupDisabled;
                playActorSound(35, s.prop);
                s.pieces = shardOffsets[currentStage][s.prop->geometry->index];
                s.count = *s.pieces;
                ++s.pieces;
                for (s.i = 0; s.i < s.count; ++s.i) {
                    s.slot = freeShardSlot();
                    if (s.slot != -1) {
#define SHARD shardSlots[s.slot].task
                        shardSlots[s.slot].flags |= ShardActive | ShardStarting;
                        shardSlots[s.slot].prop = s.prop->geometry->variant;
                        shardSlots[s.slot].piece = (unsigned char)s.i;
                        shardSlots[s.slot].mode = 0;
                        initBody(SHARD, &s.prop->position, &s.prop->rotation, 1.0f, 1.0f, 25000);
                        SHARD->launch.x = (randomUnit() + -0.5f) * 4.0f;
                        SHARD->launch.z = (randomUnit() + -0.5f) * 4.0f;
                        SHARD->launch.y = -(randomUnit() * 5.0f) - 5.0f;
                        SHARD->launch.w = 1.0f;
                        copyVector(&SHARD->velocity, &SHARD->launch);
                        SHARD->position.y -= SHARD->launch.y;
                        SHARD->position.y -= 50.0f;
#undef SHARD
                    }
                }
                s.prop->update = releaseBreakable;
                s.prop->alternate = 0;
                return;
            }
            playActorSound(55, s.prop);
            s.shake = (PropShake *)createTask(updatePropShake, 0, sizeof(PropShake), "boQua");
            s.shake->model = &s.prop->model;
            s.shake->frames = 30;
            s.shake->phase = 0;
            s.dust = (PropDust *)createTask(updatePropDust, 23000, 30 * sizeof(PropDust), "b_dust");
            s.dust->alternate = drawPropDust;
            s.dust->phase = 0;
            copyVector(&s.dust->position, &s.prop->position);
            s.chips = (PropChips *)createTask(updatePropChips, 23000, sizeof(PropChips), "b_hahe");
            s.chips->alternate = drawPropChips;
            s.chips->phase = 0;
            for (s.i = 0; s.i < 20; ++s.i)
                copyVector(&s.chips->positions[s.i], &s.prop->position);
        }
    }
    advanceModelAnimation(&s.prop->model);
    updateModelBounds(&s.prop->model);
    drawModel(&s.prop->model, 0);
}

void updatePropShake(void *task)
{
    PropShake *shake = (PropShake *)task;
    if ((stageSignals & 1) || !shake->frames) {
        zeroVector(&shake->model->rotation);
        destroyTask((Task *)task);
        return;
    }
    switch (shake->phase) {
    case 0:
        copyVector(&shake->angles, &shake->model->rotation);
        shake->amplitude.x = 0.03f;
        shake->amplitude.y = 0.0f;
        shake->amplitude.z = (randomUnit() + -0.5f) * 0.1f;
        shake->amplitude.w = 0.0f;
        ++shake->phase;
        break;
    case 1:
        if (shake->frames > 10) {
            shake->angles.x = sine(wrapAngle(shake->frames / 2.5f * 3.1415927f)) * shake->amplitude.x;
            shake->angles.z = cosine(wrapAngle(shake->frames / 2.5f * 3.1415927f)) * shake->amplitude.z;
        } else {
            shake->angles.x = sine(wrapAngle(shake->frames / 5.0f * 3.1415927f)) * shake->amplitude.x;
            shake->angles.z = cosine(wrapAngle(shake->frames / 5.0f * 3.1415927f)) * shake->amplitude.z;
        }
        copyVector(&shake->model->rotation, &shake->angles);
        shake->model->position.x += shake->angles.x * 50.0f;
        shake->model->position.z += shake->angles.z * 50.0f;
    }
    if (shake->frames)
        --shake->frames;
}
