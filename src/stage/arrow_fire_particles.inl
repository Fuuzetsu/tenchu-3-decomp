// The flame shrinks as it rises. Its darker smoke expands.
#ifdef FLAME_LAYER
#define UPDATE_LAYER updateArrowFlames
#define DRAW_LAYER drawArrowFlames
#define RENDER_LAYER renderArrowFlames
#define ALPHA_STEP 6
#else
#define UPDATE_LAYER updateArrowSmoke
#define DRAW_LAYER drawArrowSmoke
#define RENDER_LAYER renderArrowSmoke
#define ALPHA_STEP 3
#endif

void UPDATE_LAYER(void *data)
{
    ArrowFireCloud *mist = (ArrowFireCloud *)data;
    int slot;
    Vec4 delta;
    if ((stageSignals & EndStage) || mist->stop) {
        destroyTask((Task *)data);
        return;
    }
    for (slot = 0; slot < 10; ++slot) {
        switch (mist->phase[slot]) {
        case 0:
            copyVector(&mist->position[slot], mist->origin);
#ifdef FLAME_LAYER
            delta.x = (randomUnit() + -0.5f) * 10;
            delta.y = (randomUnit() + -1.0f) * 10;
            delta.z = (randomUnit() + -0.5f) * 10;
            delta.w = 0;
            addVector(&mist->position[slot], &mist->position[slot], &delta);
            scaleXYZ(&mist->velocity[slot], &delta, 0.1f);
#else
            delta.x = (randomUnit() + -0.5f) * 8;
            delta.y = (randomUnit() + -0.5f) * 2;
            delta.z = (randomUnit() + -0.5f) * 8;
            delta.w = 0;
            addVector(&mist->position[slot], &mist->position[slot], &delta);
            scaleXYZ(&mist->velocity[slot], &delta, 0.2f);
#endif
            mist->life[slot] = randomBelow(30);
            mist->size[slot] = 10;
            mist->alpha[slot] = (unsigned char)(mist->life[slot] * ALPHA_STEP);
            mist->tile[slot] = randomBelow(4);
            ++mist->phase[slot];
            break;
        case 1:
#ifdef FLAME_LAYER
            scaleXYZ(&mist->velocity[slot], &mist->velocity[slot], 0.95f);
            mist->velocity[slot].y -= 0.05f;
#else
            scaleXYZ(&mist->velocity[slot], &mist->velocity[slot], 0.9f);
            mist->velocity[slot].y -= 0.1f;
#endif
            addVector(&mist->position[slot], &mist->position[slot], &mist->velocity[slot]);
            if (mist->life[slot])
                --mist->life[slot];
            else
                mist->phase[slot] = 0;
#ifdef FLAME_LAYER
            mist->size[slot] -= 0.2f;
#else
            mist->size[slot] += 0.4f;
#endif
            if (mist->alpha[slot] >= ALPHA_STEP)
                mist->alpha[slot] = mist->alpha[slot] - ALPHA_STEP;
            if (!(mist->life[slot] % 6))
                ++mist->tile[slot];
            if (mist->tile[slot] > 3)
                mist->tile[slot] = 0;
        }
    }
    DRAW_LAYER(data);
}

void DRAW_LAYER(void *data)
{
    ArrowFireCloud *emitter = (ArrowFireCloud *)data;
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        RENDER_LAYER(emitter, screen);
}

void RENDER_LAYER(ArrowFireCloud *cloud, int screen)
{
    ApiMatrix modelMatrix, camera;
    ApiVector4 center, point;
    point = center = ApiVector4(0, 0, 0, 1);
    int i, drawn;
    TexturedPoint fog[4];
    for (i = 0; i < 10; ++i) {
        center.x += cloud->position[i].x;
        center.y += -cloud->position[i].y;
        center.z += cloud->position[i].z;
    }
    center.x /= 10;
    center.y /= 10;
    center.z /= 10;
    center.w = 1;
    effectView(screen, &camera);
    apiInverse(&modelMatrix, 0, &camera);
    modelMatrix.rows[3].x = FLOAT_COMPONENT(center.x);
    modelMatrix.rows[3].y = FLOAT_COMPONENT(center.y);
    modelMatrix.rows[3].z = FLOAT_COMPONENT(center.z);
    modelMatrix.rows[3].w = 1;
#ifdef FLAME_LAYER
    fog[0].v = fog[1].v = 96.5f / 256;
    fog[2].v = fog[3].v = 127.5f / 256;
#else
    fog[0].v = fog[1].v = 32.5f / 256;
    fog[2].v = fog[3].v = 63.5f / 256;
#endif
    apiTransform4(&point, &point, &modelMatrix);
    apiTransform4(&point, &point, &camera);
    if (rejectEffect(screen, point))
        return;
    beginEffect(screen);
#ifdef FLAME_LAYER
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
#else
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
#endif
    appendEffectFloat(point.z);
    appendEffectWord(6);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&modelMatrix);
    for (i = 0, drawn = 0; i < 10; ++i) {
        if (!cloud->phase[i])
            continue;
        if (!cloud->life[i])
            continue;
        CLOUD_CORNERS();
        fog[0].u = fog[2].u = cloud->tile[i] * 32.5f / 256;
        fog[1].u = fog[3].u = fog[0].u + 31.0f / 256;
#ifdef FLAME_LAYER
        if (i % 3)
            fog[0].color = (unsigned(cloud->alpha[i]) << 24) | 0x606060;
        else
            fog[0].color = (unsigned(cloud->alpha[i]) << 24) | 0x808080;
        fog[1].color = fog[2].color = fog[3].color = fog[0].color;
#else
        fog[0].color = fog[1].color = fog[2].color = fog[3].color =
            (unsigned(cloud->alpha[i]) << 24) | 0x101010;
#endif
        APPEND_WORLD_VERTEX(fog[0]);
        APPEND_WORLD_VERTEX(fog[1]);
        APPEND_WORLD_VERTEX(fog[3]);
        APPEND_WORLD_VERTEX(fog[2]);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
}

#undef UPDATE_LAYER
#undef DRAW_LAYER
#undef RENDER_LAYER
#undef ALPHA_STEP
