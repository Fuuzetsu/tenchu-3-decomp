// A four-frame strip occupies one row of the effect atlas.
{
    ApiMatrix world, view;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    effectView(viewIndex, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1.0f;
    v[0].z = v[1].z = v[2].z = v[3].z = 0.0f;
    v[0].v = v[1].v = (ROW + 0.5f) / 256.0f;
    v[2].v = v[3].v = (ROW + 31.5f) / 256.0f;
#ifdef TORCH_FIRE
    v[0].color = v[1].color = 0x606060;
#endif
    for (i = 0; i < PARTICLES; ++i) {
        if (!effect->phase[i])
            continue;
        if (!effect->alpha[i])
            continue;
        center = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
        world.rows[3].y = -effect->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);
        v[0].x = -effect->size[i];
        v[1].x = -effect->size[i];
        v[2].x = FLOAT_COMPONENT(effect->size[i]);
        v[3].x = FLOAT_COMPONENT(effect->size[i]);
        v[0].y = -effect->size[i];
        v[1].y = FLOAT_COMPONENT(effect->size[i]);
        v[2].y = -effect->size[i];
        v[3].y = FLOAT_COMPONENT(effect->size[i]);
        v[0].u = v[2].u = (effect->frame[i] * 32.0f + 0.5f) / 256.0f;
        v[1].u = v[3].u = v[0].u + 31.0f / 256.0f;
#ifdef LANTERN
        if (task->flags & 64)
            v[0].color = ((unsigned)effect->alpha[i] << 24) | 0x606020;
        else if (task->flags & 32)
            v[0].color = ((unsigned)effect->alpha[i] << 24) | 0x202060;
        else
            v[0].color = ((unsigned)effect->alpha[i] << 24) | 0x606060;
        v[1].color = v[2].color = v[3].color = v[0].color;
#elif defined(ALT_COLOR)
        if (task->flags & 32)
            v[0].color = ((unsigned)effect->alpha[i] << 24) | ALT_COLOR;
        else
            v[0].color = ((unsigned)effect->alpha[i] << 24) | COLOR;
        v[1].color = v[2].color = v[3].color = v[0].color;
#else
        v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)effect->alpha[i] << 24) | COLOR;
#endif
        apiTransform4(&center, &center, &world);
        apiTransform4(&center, &center, &view);
        if (rejectEffect(viewIndex, center))
            continue;
        beginEffect(viewIndex);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BLEND>));
        appendEffectFloat(center.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
#undef TORCH_FIRE
#undef LANTERN
#undef PARTICLES
#undef ROW
#undef ALT_COLOR
#undef COLOR
#undef BLEND
