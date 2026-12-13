{
    ApiMatrix world, view;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
#ifdef SNOW_DUST
    v[0].u = v[2].u = 0.5f / 256;
    v[1].u = v[3].u = 63.5f / 256;
    v[0].v = v[1].v = 192.5f / 256;
    v[2].v = v[3].v = 255.5f / 256;
    for (i = 0; i < 6; ++i) {
#else
    v[0].v = v[1].v = 128.5f / 256;
    v[2].v = v[3].v = 159.5f / 256;
    for (i = 0; i < 4; ++i) {
        if (spray->life[i] > 45)
            continue;
#endif
        world.rows[3].x = FLOAT_COMPONENT(spray->position[i].x);
        world.rows[3].y = -spray->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(spray->position[i].z);
        center = ApiVector4(0, 0, 0, 1);
        apiTransform4(&center, &center, &world);
        apiTransform4(&center, &center, &view);
        if (rejectEffect(0, center))
            continue;
        v[0].x = v[2].x = -spray->size[i];
        v[1].x = v[3].x = FLOAT_COMPONENT(spray->size[i]);
        v[0].y = v[1].y = -spray->size[i];
        v[2].y = v[3].y = FLOAT_COMPONENT(spray->size[i]);
#ifdef SNOW_DUST
        v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)(spray->alpha[i] / 2) << 24) | 0x606060;
#else
        v[0].u = v[2].u = (spray->tile[i] * 32 + 128.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.5f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)(spray->alpha[i] / 2) << 24) | 0x202020;
#endif
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(center.z);
        appendEffectWord(4);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
#undef SNOW_DUST
