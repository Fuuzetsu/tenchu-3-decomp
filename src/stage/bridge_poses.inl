// Step over attachment and health data to find the next set of poses.
for (actor = 0; actor < ACTOR_COUNT; ++actor) {
    if (world.attachments & BIT)
        worldRecordBytes += sizeof(AttachmentBatch);
}
for (actor = 0; actor < ACTOR_COUNT; ++actor) {
    if (world.health & BIT)
        worldRecordBytes += sizeof(HealthBatch);
}
delay.incoming = (PoseBatch *)&world.records[worldRecordBytes];
for (actor = 0, delay.group = 0; actor < ACTOR_COUNT; ++actor) {
#define FROM FRAMES[actor][delay.anchor]
#define TO FRAMES[actor][delay.destination]
#define NEXT delay.incoming[delay.group].first
    if (world.poses & BIT) {
        startEye.x = (float)(NEXT.x - FROM.x) / (delay.missing + 2);
        startEye.y = (float)(NEXT.y - FROM.y) / (delay.missing + 2);
        startEye.z = (float)(NEXT.z - FROM.z) / (delay.missing + 2);
        aimStep.pitch = (float)(NEXT.pitch - FROM.pitch) / (delay.missing + 2);
        aimStep.heading = (float)(NEXT.heading - FROM.heading) / (delay.missing + 2);
        for (frame = 0; frame < delay.missing; ++frame) {
            // The original computes the slot with actor on every iteration.
            delay.destination = (delay.anchor + actor + 1) % PlaybackFrames;
            TO.x = FROM.x + (short)((frame + 1) * startEye.x);
            TO.y = FROM.y + (short)((frame + 1) * startEye.y);
            TO.z = FROM.z + (short)((frame + 1) * startEye.z);
            TO.pitch = FROM.pitch + (short)((frame + 1) * aimStep.pitch);
            TO.heading = FROM.heading + (short)((frame + 1) * aimStep.heading);
        }
        ++delay.group;
#ifdef PLAYER_BANK
        worldRecordBytes += sizeof(PoseBatch);
#endif
    } else {
        for (frame = 0; frame < delay.missing; ++frame) {
            delay.destination = (delay.anchor + actor + 1) % PlaybackFrames;
            TO.x = FROM.x;
            TO.y = FROM.y;
            TO.z = FROM.z;
            TO.pitch = FROM.pitch;
            TO.heading = FROM.heading;
        }
    }
#undef NEXT
#undef TO
#undef FROM
}
