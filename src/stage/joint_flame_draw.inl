{
#ifdef WARP
    ApiMatrix world, view;
#else
    ApiMatrix view, world;
#endif
    ApiVector4 center;
    TexturedPoint v[4];
    int joint, particle;
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
#ifdef WARP
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
#endif
    v[0].u = v[2].u = 32.5f / 256;
    v[1].u = v[3].u = 63.5f / 256;
#ifdef WARP
    v[0].v = v[1].v = 160.5f / 256;
    v[2].v = v[3].v = 191.5f / 256;
    v[0].color = v[1].color = 0;
#else
    v[0].v = v[1].v = 96.5f / 256;
    v[2].v = v[3].v = 127.5f / 256;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
#endif
    for (joint = 0; joint < fire->jointCount; ++joint) {
        for (particle = 0; particle < 6; ++particle) {
#ifndef WARP
            if (!fire->alpha[joint][particle])
                continue;
#endif
            center = ApiVector4(0, 0, 0, 1);
            world.rows[3].x = FLOAT_COMPONENT(fire->position[joint][particle].x);
            world.rows[3].y = -fire->position[joint][particle].y;
            world.rows[3].z = FLOAT_COMPONENT(fire->position[joint][particle].z);
            v[0].x = -fire->size[joint][particle];
            v[0].y = -fire->size[joint][particle];
            v[1].x = FLOAT_COMPONENT(fire->size[joint][particle]);
            v[1].y = -fire->size[joint][particle];
            v[2].x = -fire->size[joint][particle];
            v[2].y = FLOAT_COMPONENT(fire->size[joint][particle]);
            v[3].x = FLOAT_COMPONENT(fire->size[joint][particle]);
            v[3].y = FLOAT_COMPONENT(fire->size[joint][particle]);
#ifdef WARP
            v[2].color = v[3].color = (unsigned(fire->alpha[joint][particle]) << 24) | 0x101060;
#else
            v[0].color = v[1].color = 0x707070;
            v[2].color = v[3].color = (unsigned(fire->alpha[joint][particle]) << 24) | 0x808080;
#endif
            apiTransform4(&center, &center, &world);
            apiTransform4(&center, &center, &view);
            if (rejectEffect(screen, center))
                continue;
            beginEffect(screen);
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
            appendEffectFloat(center.z);
            appendEffectWord(6);
            appendEffectWord(WorldTextureFormat);
            appendEffectWord(sizeof(TexturedPoint));
            appendEffectMatrix(&world);
            APPEND_QUAD(v, APPEND_WORLD_VERTEX);
            endEffect();
        }
    }
}
#undef WARP
