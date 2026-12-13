{
    ApiMatrix camera, world;
    ApiVector4 test;
    TexturedPoint v[4];
    effectView(screen, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
    for (int i = 0; i < int(sizeof(columns->phase) / sizeof(short)); ++i) {
        if (!columns->phase[i])
            continue;
        if (!columns->timer[i])
            continue;
        test.x = (columns->position[i].x + columns->base[i].x) / 2;
        test.y = -(columns->position[i].y + columns->base[i].y) / 2;
        test.z = (columns->position[i].z + columns->base[i].z) / 2;
        world.rows[3].x = FLOAT_COMPONENT(test.x);
        world.rows[3].y = FLOAT_COMPONENT(test.y);
        world.rows[3].z = FLOAT_COMPONENT(test.z);
        v[0].x = -columns->size[i] + (columns->position[i].x - test.x);
        v[0].y = -columns->size[i] + (-columns->position[i].y - test.y) * 2;
        v[1].x = (columns->position[i].x - test.x) + columns->size[i];
        v[1].y = -columns->size[i] + (-columns->position[i].y - test.y) * 2;
        v[2].x = -columns->size[i] + (columns->base[i].x - test.x);
        v[2].y = (-columns->base[i].y - test.y) * 2 + columns->size[i];
        v[3].x = (columns->base[i].x - test.x) + columns->size[i];
        v[3].y = (-columns->base[i].y - test.y) * 2 + columns->size[i];
        v[0].z = v[1].z = columns->position[i].z - test.z;
        v[2].z = v[3].z = columns->base[i].z - test.z;
        v[0].u = v[2].u = (columns->tile[i] * 32 + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
#ifdef ROCK_COLUMNS
        if (i % 2)
            v[0].color = (unsigned(columns->alpha[i]) << 24) | 0x202020;
        else
            v[0].color = (unsigned(columns->alpha[i]) << 24) | 0x0a050a;
#else
        if (i % 2)
            v[0].color = (unsigned(columns->alpha[i] * 2) << 24) | 0x202020;
        else
            v[0].color = (unsigned(columns->alpha[i] * 2) << 24) | 0x0a000a;
#endif
        v[1].color = v[2].color = v[3].color = v[0].color;
        test = ApiVector4(0, 0, 0, 1);
        apiTransform4(&test, &test, &world);
        apiTransform4(&test, &test, &camera);
#ifdef ROCK_COLUMNS
        if (rejectEffect(screen, test))
            continue;
#endif
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        appendEffectFloat(test.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
