{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
#ifndef ROTATING_MIST
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
#endif
    v[0].v = v[1].v = 160.5f / 256;
    v[2].v = v[3].v = 191.5f / 256;
    for (int i = 0; i < 24; ++i) {
        if (!layer->phase[i])
            continue;
        if (!layer->timer[i])
            continue;
        point = ApiVector4(0, 0, 0, 1);
        effectView(screen, &view);
        apiInverse(&world, 0, &view);
        world.rows[3].x = FLOAT_COMPONENT(layer->position[i].x);
        world.rows[3].y = -layer->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(layer->position[i].z);
        world.rows[3].w = 1;
#ifdef ROTATING_MIST
        enum { tint = 0x37424c };
        v[0].x = -cosine(layer->angle[i]) * layer->size[i];
        v[0].y = -sine(layer->angle[i]) * layer->size[i];
        v[1].x = sine(layer->angle[i]) * layer->size[i];
        v[1].y = -cosine(layer->angle[i]) * layer->size[i];
        v[2].x = -sine(layer->angle[i]) * layer->size[i];
        v[2].y = cosine(layer->angle[i]) * layer->size[i];
        v[3].x = cosine(layer->angle[i]) * layer->size[i];
        v[3].y = sine(layer->angle[i]) * layer->size[i];
        v[0].z = v[1].z = v[2].z = v[3].z = 0;
#else
        enum { tint = 0x30323c };
        v[0].x = -layer->size[i];
        v[0].y = -layer->size[i];
        v[1].x = FLOAT_COMPONENT(layer->size[i]);
        v[1].y = -layer->size[i];
        v[2].x = -layer->size[i];
        v[2].y = FLOAT_COMPONENT(layer->size[i]);
        v[3].x = FLOAT_COMPONENT(layer->size[i]);
        v[3].y = FLOAT_COMPONENT(layer->size[i]);
#endif
        v[0].u = v[2].u = (layer->tile[i] * 32.0f + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(layer->alpha[i]) << 24) | tint;
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        if (rejectEffect(screen, point))
            continue;
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(point.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_WORLD_VERTEX(v[0]);
        APPEND_WORLD_VERTEX(v[1]);
        APPEND_WORLD_VERTEX(v[3]);
        APPEND_WORLD_VERTEX(v[2]);
        endEffect();
    }
}
