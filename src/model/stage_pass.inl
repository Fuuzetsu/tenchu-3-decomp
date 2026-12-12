    ApiMatrix world(IDENTITY_MATRIX);
    static ApiMatrix fastWater(IDENTITY_MATRIX), slowWater(IDENTITY_MATRIX);
    static ApiMatrix grass(IDENTITY_MATRIX), silverGrass(IDENTITY_MATRIX);
    static signed char grassFrame, silverGrassFrame;
#if !DEFERRED
#define QUEUE_REMAINDER()                              \
    deferredStage.enqueue(this, group, part);          \
    part = partCount[group];                           \
    group = lastGroup;                                 \
    break
    if (!(gameFlags & SplitScreen) && drawn)
        return;
    visible = culled = 0;
#endif
    if (!(screenEffects & FogOverride))
        SetRenderState(FogEnable, 1);
    SetRenderState(DepthEnable, 1);
    SetRenderState(ColorVertexEnable, 1);
    SetRenderState(AlphaBlendEnable, 1);
    SetRenderState(LightingEnable, 0);
    SetRenderState(CullMode, CullCounterClockwise);
    SetStageState(0, AlphaOp, Modulate);
    SetStageState(0, ColorOp, Modulate);
    SetTransform(WorldSlot, &world);
    SetVertexShader(WorldTextureFormat);

#if DEFERRED
    for (unsigned group = startGroup; group <= lastGroup; ++group) {
#else
    for (unsigned group = 0; group <= lastGroup; ++group) {
#endif
        SetStreamSource(0, vertices[group], 24);
        SetIndices(indices[group], 0);
        if (loaded) {
#if DEFERRED
            unsigned part;
            if (group == startGroup)
                part = startPart;
            else
                part = 0;
            for (; part < partCount[group]; ++part) {
#else
            for (unsigned part = 0; part < partCount[group]; ++part) {
#endif
                if (PART.vertexCount > 0 && PART.indexCount > 0) {
                    if (PART.texture > -1)
                        SetTexture(0, STAGE_TEXTURES(group)[PART.texture]);
#if DEFERRED
                    // ST03/a00 resumes the last wall texture across the group boundary.
                    else if (group == startGroup && part == startPart && currentStage == 3)
                        SetTexture(0, textures[parts[209].texture]);
#endif
                    if (!stageBoundsOutsideView(
                            ApiVector3(PART.minimum.x - 50, PART.minimum.y - 50, PART.minimum.z - 50),
                            ApiVector3(PART.maximum.x + 50, PART.maximum.y + 50, PART.maximum.z + 50))) {
#if !DEFERRED
                        ++visible;
#endif
                        if (PART.alphaCutout) {
                            SetRenderState(AlphaReference, 128);
                            SetRenderState(AlphaTestEnable, 1);
                            SetRenderState(AlphaFunction, CompareGreaterEqual);
                        } else {
                            SetRenderState(AlphaReference, 1);
                            SetRenderState(AlphaTestEnable, 1);
                            SetRenderState(AlphaFunction, CompareGreaterEqual);
                        }
                        if (PART.name[0] == '~') {
                            ADDITIVE_BLEND();
                        } else {
                            ALPHA_BLEND();
                        }

#if !DEFERRED
                        if (PART.name[0] == 'z' &&
                            (currentStage == 1 || currentStage == 2 || currentStage == 3 || currentStage == 4)) {
                            QUEUE_REMAINDER();
                        }
#endif
                        if (!strcmp(PART.name, "yajirusi")) {
#if DEFERRED
                            if (!strcmp(animatedTexture, "st01sea") && startPart == 12)
                                break;
                            if (!strcmp(animatedTexture, "ayougan1") ||
                                !strcmp(animatedTexture, "st03suimen") ||
                                !strcmp(animatedTexture, "st01sea")) {
                                ALPHA_BLEND();
                            } else {
                                ADDITIVE_BLEND();
                            }
#else
                            if (!strcmp(animatedTexture, "st01sea")) {
                                QUEUE_REMAINDER();
                            }
                            if (!strcmp(animatedTexture, "ayougan1") ||
                                !strcmp(animatedTexture, "st03suimen")) {
                                ALPHA_BLEND();
                            } else {
                                QUEUE_REMAINDER();
                            }
#endif
                            SetStageState(0, TextureTransformFlags, 2);
                            fastWater.elements[2][1] -= 0.0032f;
                            SetTransform(TextureSlot0, &fastWater);
                            DRAW_STRIP();
                            if (!strcmp(animatedTexture, "ayougan1") ||
                                !strcmp(animatedTexture, "st03suimen") ||
                                !strcmp(animatedTexture, "st01sea")) {
                                ADDITIVE_BLEND();
                            }
                            slowWater.elements[2][1] -= 0.0016f;
                            SetTransform(TextureSlot0, &slowWater);
                        } else if (!strcmp(PART.name, "0kusa_anim")) {
                            // Keep the animation code shared. The immediate pass
                            // exits the loop before advancing either grass clock.
#if !DEFERRED
                            QUEUE_REMAINDER();
#endif
                            SetRenderState(CullMode, 0);
                            SetRenderState(DepthWriteEnable, 0);
                            SetStageState(0, TextureTransformFlags, 2);
                            if (grassFrame == 10) {
                                grass.elements[2][0] += 0.25f;
                                if (grass.elements[2][0] == 0.0f)
                                    grass.elements[2][1] += 0.25f;
                                grassFrame = 0;
                            }
                            SetTransform(TextureSlot0, &grass);
                            ++grassFrame;
                        } else if (!strcmp(PART.name, "zsusuki")) {
#if !DEFERRED
                            QUEUE_REMAINDER();
#endif
                            SetRenderState(CullMode, 0);
                            SetRenderState(DepthWriteEnable, 0);
                            SetStageState(0, TextureTransformFlags, 2);
                            if (silverGrassFrame == 10) {
                                silverGrass.elements[2][0] += 0.25f;
                                if (silverGrass.elements[2][0] == 0.0f)
                                    silverGrass.elements[2][1] += 0.5f;
                                silverGrassFrame = 0;
                            }
                            SetTransform(TextureSlot0, &silverGrass);
                            ++silverGrassFrame;
                        } else {
                            SetRenderState(CullMode, CullCounterClockwise);
                            SetStageState(0, TextureTransformFlags, 0);
                        }
                        DRAW_STRIP();
                    }
#if !DEFERRED
                    else {
                        ++culled;
                    }
#endif
                }
            }
        }
    }
    SetRenderState(AlphaReference, 1);
    SetRenderState(CullMode, 0);
    SetRenderState(DepthWriteEnable, 1);
    SetStageState(0, TextureTransformFlags, 0);
    SetRenderState(DestinationBlend, InverseSourceAlpha);
    SetRenderState(FogEnable, 0);
#if !DEFERRED
    drawn = 1;
#undef QUEUE_REMAINDER
#endif
