int NAME(int index)
{
    int i;
    if (REFRESH)
        return 1;
    if (jointPlayback) {
        if (index < 2)
            return 1;
        Actor *actor = jointTarget();
        if (actor && index - 2 == actor->actorIndex)
            return 1;
        return 0;
    }
    if (index < 2) {
        for (i = 0; i < InputBatchSize; ++i) {
            ActorFrame *before, *current;
            if (viewPlaybackFrame + i == 0)
                before = &playerFrames[index][PlaybackFrames - 1];
            else
                before = &playerFrames[index][viewPlaybackFrame + i - 1];
            current = &playerFrames[index][viewPlaybackFrame + i];
            FIELDS;
        }
    } else {
        index -= 2;
        for (i = 0; i < InputBatchSize; ++i) {
            ActorFrame *before, *current;
            if (viewPlaybackFrame + i == 0)
                before = &enemyFrames[index][PlaybackFrames - 1];
            else
                before = &enemyFrames[index][viewPlaybackFrame + i - 1];
            current = &enemyFrames[index][viewPlaybackFrame + i];
            FIELDS;
        }
    }
    return 0;
}
