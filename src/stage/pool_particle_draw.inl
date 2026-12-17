    ApiMatrix world, view;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    for (i = 0; i < count; ++i) {
        if (!effect->phase[i])
            continue;
        // Only particles of opposite slot and lifetime parity are drawn.
        if ((!(i % 2) && !(effect->life[i] % 2)) || (i % 2 && effect->life[i] % 2))
            continue;
        if (effect->size[i] > 512)
            continue;
        center = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
        world.rows[3].y = -effect->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);

        // Both Xbox renderers retain a disabled 18-vertex fan path.
        if (false) {
            float step = effect->size[i] / 4;
            int j;
            apiTransform4(&center, &center, &world);
            apiTransform4(&center, &center, &view);
            if (rejectEffect(0, center))
                continue;
            beginEffect(0);
            appendEffectWord(EFFECT_ADDRESS((drawTextureMesh<TriangleFan, InverseSourceAlpha>)));
            appendEffectFloat(center.z);
            appendEffectWord(6);
            appendEffectWord(WorldTextureFormat);
            appendEffectWord(sizeof(TexturedPoint));
            appendEffectMatrix(&world);
            for (j = 0; j < 18; ++j) {
                v[0].x = -effect->size[i] + (j / 2) * step;
                v[0].y = -effect->size[i] + (j % 2) * effect->size[i];
                if (j >= 16)
                    v[0].u = (effect->tile[i] * 32.0f + 31.5f) / 256;
                else
                    v[0].u = (effect->tile[i] * 32.0f + 0.5f + j * 2) / 256;
                if (j % 2)
                    v[0].v = 192.5f / 256;
                else
                    v[0].v = 223.5f / 256;
                v[0].color = ((effect->alpha[i] / meshFade) << 24) | 0x666678;
                APPEND_WORLD_VERTEX(v[0]);
            }
            appendEffectWord(j);
            endEffect();
        } else {
            v[0].x = FLOAT_COMPONENT(effect->size[i]);
            v[0].y = 0;
            v[1].x = 0;
            v[1].y = FLOAT_COMPONENT(effect->size[i]);
            v[2].x = 0;
            v[2].y = -effect->size[i];
            v[3].x = -effect->size[i];
            v[3].y = 0;
            v[0].u = v[2].u = (effect->tile[i] * 32.0f + 0.5f) / 256;
            v[1].u = v[3].u = v[0].u + 31.0f / 256;
            v[0].v = v[1].v = 192.5f / 256;
            v[2].v = v[3].v = 223.5f / 256;
            v[0].color = v[1].color = v[2].color = v[3].color =
                ((effect->alpha[i] / 4) << 24) | 0x666678;
            apiTransform4(&center, &center, &world);
            apiTransform4(&center, &center, &view);
            if (rejectEffect(0, center))
                continue;
            beginEffect(0);
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
            appendEffectFloat(center.z);
            appendEffectWord(6);
            appendEffectWord(WorldTextureFormat);
            appendEffectWord(sizeof(TexturedPoint));
            appendEffectMatrix(&world);
            APPEND_QUAD(v, APPEND_WORLD_VERTEX);
            endEffect();
        }
    }
