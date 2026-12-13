{
    ApiMatrix view, world;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
#if defined(CHARGE)
    v[0].u = v[1].u = 0.5f / 256;
    v[2].u = v[3].u = 31.5f / 256;
    v[0].v = v[2].v = 128.5f / 256;
    v[1].v = v[3].v = 159.5f / 256;
    for (i = 0; i < 10; ++i) {
#elif defined(GLYPHS)
    for (i = 0; i < 9; ++i) {
        if (effect->phase[i] < 2)
            continue;
        if (!effect->remaining[i])
            continue;
#else
    v[0].v = v[2].v = 192.5f / 256;
    v[1].v = v[3].v = 223.5f / 256;
    for (i = 0; i < 4; ++i) {
#endif
        center = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
        world.rows[3].y = -effect->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);
        v[0].x = -effect->size[i];
        v[0].y = -effect->size[i];
        v[1].x = FLOAT_COMPONENT(effect->size[i]);
        v[1].y = -effect->size[i];
        v[2].x = -effect->size[i];
        v[2].y = FLOAT_COMPONENT(effect->size[i]);
        v[3].x = FLOAT_COMPONENT(effect->size[i]);
        v[3].y = FLOAT_COMPONENT(effect->size[i]);
#if defined(GLYPHS)
        v[0].u = v[1].u = gaugeU[i] / 4096.0f;
        v[2].u = v[3].u = v[0].u + 1008.0f / 4096;
        v[0].v = v[2].v = glyphV[i] / 4096.0f;
        v[1].v = v[3].v = v[0].v + 1008.0f / 4096;
        v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(effect->alpha[i] * 2) << 24) | 0x603800;
#elif defined(DUST)
        v[0].u = v[1].u = (effect->tile[i] * 32.0f + 0.5f) / 256;
        v[2].u = v[3].u = v[0].u + 31.0f / 256;
        if (currentStage == 1)
            v[0].color = (unsigned(effect->alpha[i] / 2) << 24) | 0x707070;
        else
            v[0].color = (unsigned(effect->alpha[i] / 2) << 24) | 0x1c1a14;
        v[1].color = v[2].color = v[3].color = v[0].color;
#else
        v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(effect->alpha[i]) << 24) | 0x404080;
#endif
        apiTransform4(&center, &center, &world);
        apiTransform4(&center, &center, &view);
#ifndef CHARGE
        if (rejectEffect(screen, center))
            continue;
#endif
        beginEffect(screen);
#ifdef DUST
        if (currentStage == 1)
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        else
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
#else
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
#endif
        appendEffectFloat(center.z);
#ifdef GLYPHS
        if (i == LastSymbol)
            appendEffectWord(2);
        else
            appendEffectWord(9);
#else
        appendEffectWord(6);
#endif
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
#undef CHARGE
#undef GLYPHS
#undef DUST
