{
    Vec4 position;
    if (actor->lighting.cameraDistanceSquared < 1300.0f * 1300.0f) {
        jointPosition(&position, &actor->lighting, joint);
        createFineSpray(&position);
        createStageRipple(&position);
        createFineSnow(actor, &position);
#ifdef STAGE_DUST
        switch (currentStage) {
        case 7: case 8: case 9:
            createGroundDust(&position);
        }
#else
        createGroundDust(&position);
#endif
        switch (actor->lighting.modelId) {
        case 19:
            jointPosition(&position, &actor->lighting, joint);
            createHitSpark(&position);
            break;
        case 18:
            jointPosition(&position, &actor->lighting, joint);
            createGroundDust2(&position);
            break;
        case 27:
            jointPosition(&position, &actor->lighting, joint);
            createColoredDust(&position, 0x303030);
        }
    }
}
#undef STAGE_DUST
