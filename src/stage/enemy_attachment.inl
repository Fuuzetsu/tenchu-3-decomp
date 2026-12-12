// Shared by local simulation and playback. The two models each
// have actions that manage attachment visibility themselves.
actor->lighting.position.w = 1.0f;
actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y);
if (actor->lighting.modelId == 15) {
    if (actor->action != 54 && actor->action != 59)
        setAttachmentVisibility(&actor->lighting, 0, 0);
}
if (actor->lighting.modelId == 20) {
    if (actor->action != 58 && actor->action != 38 && actor->action != 59 && actor->action != 60) {
        if (actor->action == 87) {
            if (actor->lighting.frame < 73)
                setAttachmentVisibility(&actor->lighting, 1, 0);
            else
                setAttachmentVisibility(&actor->lighting, 0, 0);
        } else if (actor->action == 29) {
            setAttachmentVisibility(&actor->lighting, 1, 0);
        } else {
            setAttachmentVisibility(&actor->lighting, 0, 0);
        }
    }
}
