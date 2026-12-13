{
    int count = 8;
#ifdef DEATH_AURA
    ApiMatrix world, view;
#else
    ApiMatrix view, world;
#endif
    ApiVector4 point;
    float distance;
    TexturedPoint v[4];
    int i;
    if (!screen)
        distance = distanceXYZ(&primaryCamera->eye, &effect->center[0]);
    else
        distance = distanceXYZ(&secondaryCamera->eye, &effect->center[0]);
#ifdef VANISH_EMBERS
    if (distance > 1000)
        count = 1;
    else if (distance > 500)
        count = 2;
#else
    if (distance > 1000)
        count = 2;
    else if (distance > 500)
        count = 4;
#endif
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
#ifdef DEATH_AURA
    v[0].v = v[1].v = 160.5f / 256;
    v[2].v = v[3].v = 191.5f / 256;
#else
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
#endif
    for (i = 0; i < count; ++i) {
#ifdef DEATH_AURA
        if (!layer->phase[i])
            continue;
#endif
        if (!layer->timer[i])
            continue;
#ifdef DEATH_AURA
        point = ApiVector4(0, 0, 0, 1);
#endif
        world.rows[3].x = FLOAT_COMPONENT(layer->position[i].x);
        world.rows[3].y = -layer->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(layer->position[i].z);
        v[0].x = -layer->size[i];
        v[0].y = -layer->size[i];
        v[1].x = FLOAT_COMPONENT(layer->size[i]);
        v[1].y = -layer->size[i];
        v[2].x = -layer->size[i];
        v[2].y = FLOAT_COMPONENT(layer->size[i]);
        v[3].x = FLOAT_COMPONENT(layer->size[i]);
        v[3].y = FLOAT_COMPONENT(layer->size[i]);
#ifdef DEATH_AURA
        v[0].u = v[2].u = (layer->tile[i] * 32.0f + 0.5f) / 256;
#else
        v[0].u = v[2].u = (layer->tile[i] * 32 + 0.5f) / 256;
#endif
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
#ifdef VANISH_EMBERS
        v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(layer->alpha[i]) << 24) | 0x600000;
#else
#ifdef DEATH_AURA
        if (i < count / 2)
            v[0].color = (unsigned(layer->alpha[i]) << 24) | 0x1e0000;
        else
            v[0].color = (unsigned(layer->alpha[i]) << 24) | 0x965aeb;
#else
        if (effect->remaining[index] < 60) {
            unsigned char red = (unsigned char)((60 - effect->remaining[index]) / 4);
            v[0].color = (unsigned(layer->alpha[i]) << 24) | ((unsigned(red) << 16) + 0x080808);
        } else
            v[0].color = (unsigned(layer->alpha[i]) << 24) | 0x080808;
#endif
        v[1].color = v[2].color = v[3].color = v[0].color;
#endif
#ifndef DEATH_AURA
        point = ApiVector4(0, 0, 0, 1);
#endif
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        if (rejectEffect(screen, point))
            continue;
        beginEffect(screen);
#ifdef DEATH_AURA
        if (i < count / 2)
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        else
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
#else
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
#endif
        appendEffectFloat(point.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
#undef VANISH_EMBERS
#undef DEATH_AURA
