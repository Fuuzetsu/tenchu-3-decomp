#if WINDOW_STAGE != 2
StageWindow *START_WINDOWS()
{
    StageWindow *window = (StageWindow *)createTask(UPDATE_WINDOWS, 23000, sizeof(StageWindow), "winlt");
#if WINDOW_STAGE == 3
    int i;
#elif WINDOW_STAGE == 26
    Vec4 from, to;
#endif
    if (window) {
        window->alternate = DRAW_WINDOWS;
        window->group = 17;
        window->flash = 0;
        window->u = 0;
        window->v = 0;
#if WINDOW_STAGE == 3
        for (i = 0; i < 5; ++i)
            createSpotlight(&stage3SpotAxes[i][0], &stage3SpotAxes[i][1],
                            stage3SpotRadii[i][0], stage3SpotRadii[i][1], 0x20303030);
#endif
    }
#if WINDOW_STAGE == 6
    createStage6Spotlights();
#elif WINDOW_STAGE == 26
#define SPOT(startX, startY, startZ, endX, endY, endZ, radius, tint) \
    from.x = startX; from.y = startY; from.z = startZ; from.w = 1; \
    to.x = endX; to.y = endY; to.z = endZ; to.w = 1; \
    createSpotlight(&from, &to, radius, radius, tint)
    SPOT(8623.5f, -919, -9678, 8623.5f, -55, -9939.5f, 213.5f, 0x20808080);
    SPOT(8420.5f, -906, -7286.5f, 8420.5f, -83, -7652.5f, 139.5f, 0x20808080);
    SPOT(7400, -250, -7300, 7450, -70, -7200, 6, 0x1c808080);
    SPOT(7370, -250, -7350, 7410, -60, -7250, 10, 0x20808080);
    SPOT(7335, -250, -7300, 7350, -40, -7200, 4, 0x1c808080);
#undef SPOT
#endif
    activeWindow = window;
    return (StageWindow *)activeWindow;
}
#endif

void UPDATE_WINDOWS(void *data)
{
    StageWindow *window = (StageWindow *)data;
    if (stageSignals & EndStage) {
        activeWindow = 0;
        destroyTask((Task *)data);
        return;
    }
#include "window_scroll.inl"
#if WINDOW_STAGE == 2
    window->streak -= 1.1f;
    if (window->streak <= 0)
        window->streak += 64;
    if (currentStage == 2)
        window->flash = (short)thunderFlashActive();
#endif
    DRAW_WINDOWS(data);
}

void DRAW_WINDOWS(void *data)
{
#if WINDOW_STAGE == 10
    StageWindow *current = (StageWindow *)data;
    int i, viewCount = 1, screen;
    Vec4 origin;
    if (gameFlags & SplitScreen)
        viewCount = 2;
    for (screen = 0; screen < viewCount; ++screen) {
        effectViewIndex = screen;
        for (i = 0; i < 1; ++i) {
            origin.x = BEAMS[i][3].x;
            origin.y = BEAMS[i][3].y;
            origin.z = BEAMS[i][3].z;
            origin.w = 1;
            DRAW_BEAM(current, i, 0);
        }
    }
#else
    StageWindow *window = (StageWindow *)data;
    int i;
    Vec4 base;
#if WINDOW_STAGE == 6
    base.x = BEAMS[0][0].x;
    base.y = BEAMS[0][0].y;
    base.z = BEAMS[0][0].z;
    base.w = 1;
    if (!positionIsActive(&base))
        return;
#elif WINDOW_STAGE == 26
    if (missionFlags & 1)
        return;
#endif
    for (i = 0; i < int(sizeof(BEAMS) / sizeof(BEAMS[0])); ++i) {
        base.x = BEAMS[i][3].x;
        base.y = BEAMS[i][3].y;
        base.z = BEAMS[i][3].z;
        base.w = 1;
#if WINDOW_STAGE == 2
        if (i < 18) {
            base.x += 5426;
            base.z -= 665;
        }
#endif
#if WINDOW_STAGE == 26
        DRAW_BEAM(window, i, 0);
#else
        if (positionIsActive(&base))
            DRAW_BEAM(window, i, 0);
#endif
    }
#endif
}
#undef START_WINDOWS
#undef UPDATE_WINDOWS
#undef DRAW_WINDOWS
#undef DRAW_BEAM
#undef BEAMS
#undef WINDOW_STAGE
