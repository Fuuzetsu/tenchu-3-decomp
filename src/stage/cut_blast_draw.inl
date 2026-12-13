{
    enum { particles = sizeof(layer->life) / sizeof(short) };
#ifndef BLAST_SHADOWS
    float topUV = ATLAS_TOP / 256;
    float bottomUV = topUV + 31.0f / 256;
#endif
    ApiMatrix view, inverse;
    int particle;
    effectView(0, &view);
    apiInverse(&inverse, 0, &view);
    inverse.rows[3].w = 1;
    for (particle = 0; particle < particles; ++particle) {
        unsigned color;
        float texLeft, texRight;
#ifdef BLAST_SHADOWS
        float topUV, bottomUV;
#endif
#if defined(BLAST_FIRE) || defined(BLAST_HAZE)
        float radiusCos, radiusSin;
#else
        float radius;
#endif
        TexturedPoint vertices[4];
        if (!layer->phase[particle])
            continue;
        if (!layer->life[particle])
            continue;
        color = toARGB((unsigned(layer->alpha[particle]) << 24) | BLAST_TINT);
#ifdef BLAST_SHADOWS
        texLeft = ((((layer->tile[particle] % 2) * 64 + 128) << 4) + 8) / 4096.0f;
        texRight = texLeft + 63.0f / 256;
        topUV = ((((layer->tile[particle] / 2) * 64 + 128) << 4) + 8) / 4096.0f;
        bottomUV = topUV + 63.0f / 256;
#else
        texLeft = (((layer->tile[particle] * 32) << 4) + 8) / 4096.0f;
        texRight = texLeft + 31.0f / 256;
#endif
#if defined(BLAST_FIRE) || defined(BLAST_HAZE)
        radiusCos = cosine(layer->angle[particle]) * layer->radius[particle];
        radiusSin = sine(layer->angle[particle]) * layer->radius[particle];
        vertices[0].set(-radiusCos, radiusSin, 0, color, texLeft, topUV);
        vertices[1].set(radiusSin, radiusCos, 0, color, texRight, topUV);
        vertices[2].set(-radiusSin, -radiusCos, 0, color, texLeft, bottomUV);
        vertices[3].set(radiusCos, -radiusSin, 0, color, texRight, bottomUV);
#else
        radius = FLOAT_COMPONENT(layer->radius[particle]);
        if (radius > 1000)
            continue;
        vertices[0].set(-radius, radius, 0, color, texLeft, topUV);
        vertices[1].set(radius, radius, 0, color, texRight, topUV);
        vertices[2].set(-radius, -radius, 0, color, texLeft, bottomUV);
        vertices[3].set(radius, -radius, 0, color, texRight, bottomUV);
#endif

#ifdef BLAST_SMOKE
        ApiVector3 origin;
#else
        ApiVector4 origin;
#endif
        origin.x = FLOAT_COMPONENT(layer->position[particle].x);
        origin.y = FLOAT_COMPONENT(layer->position[particle].y);
        origin.z = FLOAT_COMPONENT(layer->position[particle].z);
        inverse.rows[3].x = origin[0];
        inverse.rows[3].y = -origin[1];
        inverse.rows[3].z = origin[2];
        origin.x = origin.y = origin.z = 0;
#ifdef BLAST_SMOKE
        apiTransformCoord(&origin, &origin, &inverse);
        apiTransformCoord(&origin, &origin, &view);
#else
        origin.w = 1;
        apiTransform4(&origin, &origin, &inverse);
        apiTransform4(&origin, &origin, &view);
#endif
#if defined(BLAST_FIRE) || defined(BLAST_SHADOWS)
        if (rejectEffect(0, origin))
            continue;
#endif
        beginEffect(0);
#ifdef BLAST_SHADOWS
        appendEffectWord(EFFECT_ADDRESS(subtractTextureQuad));
#else
#ifdef BLAST_FIRE
        if (particle >= 10)
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        else
#endif
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
#endif
        appendEffectFloat(origin.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&inverse);
        APPEND_QUAD(vertices, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
#undef BLAST_TINT
#undef ATLAS_TOP
