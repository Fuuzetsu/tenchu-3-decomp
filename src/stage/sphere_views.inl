    int numScreens = 1, screen;
    Vec4 delta;
    if (!positionIsActive(&effect->center))
        return;
    if (distanceSquared(&effect->center, &primaryCamera->target) > 9000000 && !(gameFlags & SplitScreen))
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        if (!screen)
            subtractVector(&delta, &primaryCamera->eye, &effect->center);
        else
            subtractVector(&delta, &secondaryCamera->eye, &effect->center);
        normalizedVector(&delta, &delta);
        scaleXYZ(&delta, &delta, effect->radius * 0.25f);
        addVector(&effect->slice[0], &effect->center, &delta);
        addVector(&effect->slice[1], &effect->slice[0], &delta);
        addVector(&effect->slice[2], &effect->slice[1], &delta);
        renderSphereGlow(effect, screen);
    }
