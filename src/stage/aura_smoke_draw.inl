{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    int i;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
#ifdef ROTATING_BREATH
    v[0].v = v[1].v = 160.5f / 256;
    v[2].v = v[3].v = 191.5f / 256;
#else
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
#endif
    for (i = 0; i < 8; ++i) {
        if (!smoke->phase[i])
            continue;
        if (!smoke->timer[i])
            continue;
        if (!smoke->alpha[i])
            continue;
        point = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(smoke->position[i].x);
        world.rows[3].y = -smoke->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(smoke->position[i].z);
#ifdef ROTATING_BREATH
        float cosineSize = cosine(smoke->angle[i]) * smoke->size[i];
        float sineSize = sine(smoke->angle[i]) * smoke->size[i];
        v[0].x = 0.0f - cosineSize;
        v[0].y = 0.0f - sineSize;
        v[1].x = FLOAT_COMPONENT(sineSize);
        v[1].y = 0.0f - cosineSize;
        v[2].x = 0.0f - sineSize;
        v[2].y = FLOAT_COMPONENT(cosineSize);
        v[3].x = FLOAT_COMPONENT(cosineSize);
        v[3].y = FLOAT_COMPONENT(sineSize);
        v[0].u = v[2].u = (smoke->tile[i] * 32.0f + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(smoke->alpha[i]) << 24) | ((smoke->color & 0xff) << 16) |
            (smoke->color & 0xff00) | ((smoke->color & 0xff0000) >> 16);
#else
        v[0].x = -smoke->size[i];
        v[1].x = FLOAT_COMPONENT(smoke->size[i]);
        v[2].x = -smoke->size[i];
        v[3].x = FLOAT_COMPONENT(smoke->size[i]);
        v[0].y = -smoke->size[i];
        v[1].y = -smoke->size[i];
        v[2].y = FLOAT_COMPONENT(smoke->size[i]);
        v[3].y = FLOAT_COMPONENT(smoke->size[i]);
        v[0].u = v[1].u = (smoke->tile[i] * 32.0f + 0.5f) / 256;
        v[2].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(smoke->alpha[i]) << 24) | 0x707070;
#endif
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        if (rejectEffect(0, point))
            continue;
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(point.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
