// The two six-stage ranges share the texture bank. Cooperative stages
// also request the joint stealth effect, which this release path leaves alone.
#ifdef COOPERATIVE
#define STAGE_BASE 20
#define LOAD_SCENE loadCoopResources
#define RELEASE_SCENE releaseCoopResources
#define MODEL_LIST coopModels
#else
#define STAGE_BASE 10
#define LOAD_SCENE loadMultiResources
#define RELEASE_SCENE releaseMultiResources
#define MODEL_LIST pairModels
#endif

#define LOAD_TEXTURE(offset, file)                            \
    case STAGE_BASE + offset:                                 \
        if (textureCache.loadGroup(file, 0x200000))           \
            ++load->phase;                                    \
        break

int LOAD_SCENE(StageLoad *load)
{
    int done = 0;
    ModelRequest players[24];
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
    case 1:
        if (!load->loaded)
            break;
        switch (currentStage) {
        LOAD_TEXTURE(0, "multi_texture_ST10.con");
        LOAD_TEXTURE(1, "multi_texture_ST11.con");
        LOAD_TEXTURE(2, "multi_texture_ST12.con");
        LOAD_TEXTURE(3, "multi_texture_ST13.con");
        LOAD_TEXTURE(4, "multi_texture_ST14.con");
        LOAD_TEXTURE(5, "multi_texture_ST15.con");
        }
        break;
    case 2:
        load->loaded = 1;
        if (!onlineSessionActive()) {
            if (textureCache.loadGroup("multi_moji_E.con", 0x200000))
                ++load->phase;
        } else {
            ++load->phase;
        }
        break;
    case 3:
        if (!load->loaded)
            break;
#ifdef COOPERATIVE
        if (textureCache.loadGroup("joint_stealth.con", 0x200000))
            ++load->phase;
#else
        ++load->phase;
#endif
        break;
    case 4:
        mergeModelRequests(players, selectedModels(stageLayout), selectedModels(secondLayout));
        mergeModelRequests(mergedModels, MODEL_LIST[currentStage - STAGE_BASE], players);
        ++load->phase;
        load->request = 0;
        load->modelPhase = 0;
    case 5:
        if (loadModelRequests(load, mergedModels))
            ++load->phase;
        break;
    case 6:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int RELEASE_SCENE()
{
    switch (currentStage) {
    case STAGE_BASE:     textureCache.releaseGroup("multi_texture_ST10.con"); break;
    case STAGE_BASE + 1: textureCache.releaseGroup("multi_texture_ST11.con"); break;
    case STAGE_BASE + 2: textureCache.releaseGroup("multi_texture_ST12.con"); break;
    case STAGE_BASE + 3: textureCache.releaseGroup("multi_texture_ST13.con"); break;
    case STAGE_BASE + 4: textureCache.releaseGroup("multi_texture_ST14.con"); break;
    case STAGE_BASE + 5: textureCache.releaseGroup("multi_texture_ST15.con");
    }
    if (!onlineSessionActive())
        textureCache.releaseGroup("multi_moji_E.con");
    return releaseModelRequests(mergedModels);
}

#undef LOAD_TEXTURE
#undef STAGE_BASE
#undef LOAD_SCENE
#undef RELEASE_SCENE
#undef MODEL_LIST
