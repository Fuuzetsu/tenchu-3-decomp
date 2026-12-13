void UPDATE_RIBBON(EquipmentAttachment *item)
{
    int i;
    AttachmentRibbon *ribbon = &item->ribbon;
    if ((stageSignals & 1) || !(item->parentModel->renderFlags & 0x200000)) {
        ribbon->history = 0;
        return;
    }
    // Until the ring fills, repeat the oldest valid sample at the tail.
    if (ribbon->history) {
        for (i = 0; i < 8; ++i) {
            if (i < ribbon->history) {
                copyVector(&ribbon->tip[i], &item->trail[(item->trailIndex - i) & 7][1]);
                copyVector(&ribbon->inner[i], &item->trail[(item->trailIndex - i) & 7][0]);
            } else {
                copyVector(&ribbon->tip[i], &item->trail[(item->trailIndex - ribbon->history) & 7][1]);
                copyVector(&ribbon->inner[i], &item->trail[(item->trailIndex - ribbon->history) & 7][0]);
            }
        }
    } else {
        for (i = 0; i < 8; ++i) {
            copyVector(&ribbon->tip[i], &item->trail[item->trailIndex & 7][1]);
            copyVector(&ribbon->inner[i], &item->trail[item->trailIndex & 7][0]);
        }
    }
    for (i = 0; i < 8; ++i) {
        Vec4 delta;
        subtractVector(&delta, &ribbon->tip[i], &ribbon->inner[i]);
#ifdef CAPTURE_RIBBON
        scaleXYZ(&delta, &delta, i * (0.8f / 7) + 0.2f);
#else
        if (item->id == 20)
            scaleXYZ(&delta, &delta, 0.5f);
        else if (item->id == 33)
            scaleXYZ(&delta, &delta, 0.1f);
        else
            scaleXYZ(&delta, &delta, 0.8f);
#endif
        addVector(&ribbon->inner[i], &ribbon->inner[i], &delta);
        ribbon->subdivisions = 8;
    }
    DRAW_RIBBON(item);
    if (ribbon->history < 7)
        ++ribbon->history;
}

void DRAW_RIBBON(EquipmentAttachment *item)
{
    AttachmentRibbon *ribbon = &item->ribbon;
    int numViews = 1, screen;
    if ((stageSignals & 1) || !(item->parentModel->renderFlags & 0x200000))
        return;
    if (gameFlags & SplitScreen)
        numViews = 2;
    for (screen = 0; screen < numViews; ++screen) {
        effectViewIndex = screen;
#ifdef CAPTURE_RIBBON
        drawCaptureRibbon(ribbon, item);
#else
        drawSolidRibbon(ribbon, item);
#endif
    }
}
