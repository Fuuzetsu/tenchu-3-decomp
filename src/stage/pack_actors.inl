// Each block has one entry per set bit in actor order.
items = (AttachmentBatch *)&world->records[worldRecordBytes];
for (i = 0, count = 0; i < ACTOR_COUNT; ++i) {
    if (world->attachments & BIT) {
        for (frame = 0; frame < InputBatchSize; ++frame)
            items[count].model[frame] = FRAMES[i][viewPlaybackFrame + frame].attachment;
        ++count;
        worldRecordBytes += sizeof(AttachmentBatch);
    }
}

values = (HealthBatch *)&world->records[worldRecordBytes];
for (i = 0, count = 0; i < ACTOR_COUNT; ++i) {
    if (world->health & BIT) {
        for (frame = 0; frame < InputBatchSize; ++frame) {
            values[count].value[frame].current = (unsigned char)FRAMES[i][viewPlaybackFrame + frame].health;
            values[count].value[frame].previous = (unsigned char)FRAMES[i][viewPlaybackFrame + frame].previousHealth;
        }
        ++count;
        worldRecordBytes += sizeof(HealthBatch);
    }
}

moves = (PoseBatch *)&world->records[worldRecordBytes];
for (i = 0, count = 0; i < ACTOR_COUNT; ++i) {
    if (world->poses & BIT) {
        moves[count].first.x = FRAMES[i][viewPlaybackFrame].x;
        moves[count].first.y = FRAMES[i][viewPlaybackFrame].y;
        moves[count].first.z = FRAMES[i][viewPlaybackFrame].z;
        moves[count].first.pitch = FRAMES[i][viewPlaybackFrame].pitch;
        moves[count].first.heading = FRAMES[i][viewPlaybackFrame].heading;
        moves[count].last.x = FRAMES[i][viewPlaybackFrame + 3].x;
        moves[count].last.y = FRAMES[i][viewPlaybackFrame + 3].y;
        moves[count].last.z = FRAMES[i][viewPlaybackFrame + 3].z;
        moves[count].last.pitch = FRAMES[i][viewPlaybackFrame + 3].pitch;
        moves[count].last.heading = FRAMES[i][viewPlaybackFrame + 3].heading;
        ++count;
        worldRecordBytes += sizeof(PoseBatch);
    }
}

changes = (AnimationBatch *)&world->records[worldRecordBytes];
for (i = 0, count = 0; i < ACTOR_COUNT; ++i) {
    if (world->animations & BIT) {
        for (frame = 0; frame < InputBatchSize; ++frame) {
#define CHANGE FRAMES[i][viewPlaybackFrame + frame].change
#ifdef PLAYER_BANK
            changes[count].source[frame] = CHANGE.source | ((CHANGE.alternate & 1) << 7);
#else
            changes[count].source[frame] = CHANGE.source;
#endif
            changes[count].change[frame].actorIndex = CHANGE.actorIndex;
            changes[count].change[frame].blendFrames = CHANGE.blendFrames;
            changes[count].change[frame].animation = CHANGE.animation;
            changes[count].change[frame].unknown = CHANGE.unknownByte;
#undef CHANGE
        }
        ++count;
        worldRecordBytes += sizeof(AnimationBatch);
    }
}
