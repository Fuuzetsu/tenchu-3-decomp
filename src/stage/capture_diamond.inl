// Torches use the requested viewport. Aura2 and TRmir use the full first view.
{
#ifdef FULL_CAPTURE
    enum { viewIndex = 0 };
#endif
    ApiMatrix world, view, projection;
    ApiVector4 point;
    TexturedPoint v[4];
    int i;
    effectProjection(viewIndex, &projection);
    effectView(viewIndex, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1.0f;
    v[0].z = v[1].z = v[2].z = v[3].z = 0.0f;
#ifdef FULL_CAPTURE
    v[0].color = v[1].color = v[2].color = v[3].color = 0x80ffffff;
#endif
#ifdef MIRROR_CAPTURE
    for (i = 0; i < 60; ++i) {
#else
    for (i = 0; i < 8; ++i) {
        if (!effect->phase[i])
            continue;
#endif
        world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
        world.rows[3].y = -effect->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);
#ifdef MIRROR_CAPTURE
        v[0].x = -8;
        v[1].x = 8;
        v[2].x = -8;
        v[3].x = 8;
        v[0].y = -8;
        v[1].y = -8;
        v[2].y = 8;
        v[3].y = 8;
#else
        v[0].x = -effect->size[i];
        v[1].x = 0.0f;
        v[2].x = 0.0f;
        v[3].x = FLOAT_COMPONENT(effect->size[i]);
        v[0].y = 0.0f;
        v[1].y = -effect->size[i];
        v[2].y = FLOAT_COMPONENT(effect->size[i]);
        v[3].y = 0.0f;
#endif
#ifndef FULL_CAPTURE
        v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)effect->alpha[i] << 24) | 0xffffff;

        float divisor = gameFlags & SplitScreen ? 2.0f : 1.0f;
        int half = viewIndex;
        if (onlineSessionActive()) {
            divisor = 1.0f;
            half = 0;
        }
#endif
        for (int j = 0; j < 4; ++j) {
            point.x = FLOAT_COMPONENT(v[j].x);
            point.y = FLOAT_COMPONENT(v[j].y);
            point.z = FLOAT_COMPONENT(v[j].z);
            point.w = 1.0f;
            apiTransform4(&point, &point, &world);
            apiTransform4(&point, &point, &view);
            apiTransform4(&point, &point, &projection);
            if (point.w != 0.0f) {
                point.x /= point.w;
                point.y /= point.w;
            }
#ifdef FULL_CAPTURE
            point.x = captureWidth / 4.0f * point.x + captureWidth / 4.0f;
#else
            point.x = captureWidth / 4.0f * point.x + captureWidth / 4.0f + half * (captureWidth / 2.0f);
#endif
            point.y = -(captureHeight / 2.0f) * point.y + captureHeight / 2.0f;
#ifdef FULL_CAPTURE
            v[j].u = ((randomUnit() + (-0.5f)) * 10.0f + point.x) * 2.0f;
#else
            v[j].u = ((randomUnit() + (-0.5f)) * 10.0f + point.x) * 2.0f / divisor;
#endif
            v[j].v = (randomUnit() + (-0.5f)) * 10.0f + point.y;
            if (v[j].u < 0.0f)
                v[j].u = 0.0f;
            else if (v[j].u > captureWidth)
                v[j].u = captureWidth;
            if (v[j].v < 0.0f)
                v[j].v = 0.0f;
            else if (v[j].v > captureHeight)
                v[j].v = captureHeight;
        }
        point = ApiVector4(0, 0, 0, 1);
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        if (rejectEffect(viewIndex, point))
            continue;
        beginEffect(viewIndex);
        appendEffectWord(EFFECT_ADDRESS(drawCaptureQuad));
        appendEffectFloat(point.z);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
