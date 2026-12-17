// The variable records are organized by field, then by actor.
// An absent bit repeats the last value, including across the ring boundary.
#define SAMPLE FRAMES[actor][BASE + frame]
#define PREVIOUS()                                                            \
    ActorFrame *previous;                                                      \
    if (BASE + frame == 0)                                                     \
        previous = &FRAMES[actor][PlaybackFrames - 1];                         \
    else                                                                       \
        previous = &FRAMES[actor][BASE + frame - 1]

mappedItems = (AttachmentBatch *)&world.records[worldRecordBytes];
for (actor = 0, group = 0; actor < ACTOR_COUNT; ++actor) {
    if (world.attachments & BIT) {
        for (frame = 0; frame < InputBatchSize; ++frame)
            SAMPLE.attachment = mappedItems[group].model[frame];
        ++group;
        worldRecordBytes += sizeof(AttachmentBatch);
    } else {
        for (frame = 0; frame < InputBatchSize; ++frame) {
            PREVIOUS();
            SAMPLE.attachment = previous->attachment;
        }
    }
}

life = (HealthBatch *)&world.records[worldRecordBytes];
for (actor = 0, group = 0; actor < ACTOR_COUNT; ++actor) {
    if (world.health & BIT) {
        for (frame = 0; frame < InputBatchSize; ++frame) {
            SAMPLE.health = life[group].value[frame].current;
            SAMPLE.previousHealth = life[group].value[frame].previous;
        }
        ++group;
        worldRecordBytes += sizeof(HealthBatch);
    } else {
        for (frame = 0; frame < InputBatchSize; ++frame) {
            PREVIOUS();
            SAMPLE.health = previous->health;
            SAMPLE.previousHealth = previous->previousHealth;
        }
    }
}

pose = (PoseBatch *)&world.records[worldRecordBytes];
for (actor = 0, group = 0; actor < ACTOR_COUNT; ++actor) {
    if (world.poses & BIT) {
        travel.x = (pose[group].last.x - pose[group].first.x) / 3.0f;
        travel.y = (pose[group].last.y - pose[group].first.y) / 3.0f;
        travel.z = (pose[group].last.z - pose[group].first.z) / 3.0f;
        aimStep.pitch = (pose[group].last.pitch - pose[group].first.pitch) / 3.0f;
        aimStep.heading = (pose[group].last.heading - pose[group].first.heading) / 3.0f;
        for (frame = 0; frame < InputBatchSize; ++frame) {
            SAMPLE.x = pose[group].first.x + (short)(frame * travel.x);
            SAMPLE.y = pose[group].first.y + (short)(frame * travel.y);
            SAMPLE.z = pose[group].first.z + (short)(frame * travel.z);
            SAMPLE.pitch = pose[group].first.pitch + (short)(frame * aimStep.pitch);
            SAMPLE.heading = pose[group].first.heading + (short)(frame * aimStep.heading);
        }
        ++group;
        worldRecordBytes += sizeof(PoseBatch);
    } else {
        for (frame = 0; frame < InputBatchSize; ++frame) {
            PREVIOUS();
            SAMPLE.x = previous->x;
            SAMPLE.y = previous->y;
            SAMPLE.z = previous->z;
            SAMPLE.pitch = previous->pitch;
            SAMPLE.heading = previous->heading;
        }
    }
}

action = (AnimationBatch *)&world.records[worldRecordBytes];
for (actor = 0, group = 0; actor < ACTOR_COUNT; ++actor) {
    if (world.animations & BIT) {
        for (frame = 0; frame < InputBatchSize; ++frame) {
#ifdef PLAYER_BANK
            SAMPLE.change.source = action[group].source[frame] & 0x7f;
#else
            SAMPLE.change.source = action[group].source[frame];
#endif
            SAMPLE.change.actorIndex = action[group].change[frame].actorIndex;
            SAMPLE.change.blendFrames = action[group].change[frame].blendFrames;
            SAMPLE.change.animation = action[group].change[frame].animation;
            SAMPLE.change.unknownByte = action[group].change[frame].unknown;
#ifdef PLAYER_BANK
            SAMPLE.change.alternate = (action[group].source[frame] & 0x80) >> 7;
#endif
        }
        ++group;
        worldRecordBytes += sizeof(AnimationBatch);
    } else {
        for (frame = 0; frame < InputBatchSize; ++frame) {
            PREVIOUS();
            SAMPLE.change.source = previous->change.source;
            SAMPLE.change.actorIndex = previous->change.actorIndex;
            SAMPLE.change.blendFrames = previous->change.blendFrames;
            SAMPLE.change.animation = previous->change.animation;
            SAMPLE.change.unknownByte = previous->change.unknownByte;
#ifdef PLAYER_BANK
            SAMPLE.change.alternate = previous->change.alternate;
#endif
        }
    }
}
#undef PREVIOUS
#undef SAMPLE
