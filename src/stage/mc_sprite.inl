    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    effectView(view, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
#ifdef MC_FLASH
    enum { Slots = 4, Top = 160, Color = 0xff9000 };
#else
    enum { Slots = 6, Top = 32, Color = 0x101010 };
#endif
    face[0].v = face[1].v = (Top + 0.5f) / 256;
    face[2].v = face[3].v = (Top + 31.5f) / 256;
    for (int i = 0; i < Slots; ++i) {
#ifdef MC_FLASH
        if (!effect->alpha[i])
            continue;
#else
        if (!effect->phase[i])
            continue;
        if (!effect->life[i])
            continue;
#endif
        test = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
        world.rows[3].y = -effect->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);
        face[0].x = -effect->radius[i];
        face[1].x = 0;
        face[2].x = 0;
        face[3].x = FLOAT_COMPONENT(effect->radius[i]);
        face[0].y = 0;
        face[1].y = FLOAT_COMPONENT(effect->radius[i]);
        face[2].y = -effect->radius[i];
        face[3].y = 0;
        face[0].u = face[2].u = (effect->tile[i] * 32.0f + 0.5f) / 256;
        face[1].u = face[3].u = face[0].u + 31.0f / 256;
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(effect->alpha[i]) << 24) | Color;
        QUEUE_EFFECT_QUAD(view, world, viewMatrix, test, face, drawTextureQuad<MC_BLEND>, 6, continue);
    }
#undef MC_FLASH
#undef MC_BLEND
