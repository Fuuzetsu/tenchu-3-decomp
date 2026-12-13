{
    float topUV = ATLAS_TOP / 256.0f;
    float bottomUV = topUV + 31.0f / 256;
    ApiMatrix view, inverse;
    int particle;
    effectView(0, &view);
    apiInverse(&inverse, 0, &view);
    inverse.rows[3].w = 1;
    for (particle = 0; particle < PARTICLES; ++particle) {
        unsigned color;
        float texLeft, texRight, radiusCos, radiusSin;
        TexturedPoint vertices[4];
#ifdef LIFE_SMOKE
        if (!layer->alpha[particle])
            continue;
#endif
        if (!layer->timer[particle])
            continue;
#ifdef LIFE_SMOKE
        if (effect->mode == LifeStarting)
            color = toARGB((unsigned(layer->alpha[particle]) << 24) | 0x606060);
        else
            color = toARGB((unsigned(layer->alpha[particle]) << 24) | 0x101010);
#else
        if (particle % 3)
            color = (unsigned(layer->alpha[particle]) << 24) | 0x2020a0;
        else
            color = (unsigned(layer->alpha[particle]) << 24) | 0x3040b0;
#endif
        texLeft = (((layer->tile[particle] * 32) << 4) + 8) / 4096.0f;
        texRight = texLeft + 31.0f / 256;
        radiusCos = cosine(layer->angle[particle]) * layer->size[particle];
        radiusSin = sine(layer->angle[particle]) * layer->size[particle];
        vertices[0].set(-radiusCos, radiusSin, 0, color, texLeft, topUV);
        vertices[1].set(radiusSin, radiusCos, 0, color, texRight, topUV);
        vertices[2].set(-radiusSin, -radiusCos, 0, color, texLeft, bottomUV);
        vertices[3].set(radiusCos, -radiusSin, 0, color, texRight, bottomUV);

        ApiVector4 origin;
        origin.x = FLOAT_COMPONENT(layer->position[particle].x);
        origin.y = FLOAT_COMPONENT(layer->position[particle].y);
        origin.z = FLOAT_COMPONENT(layer->position[particle].z);
        inverse.rows[3].x = origin[0];
        inverse.rows[3].y = -origin[1];
        inverse.rows[3].z = origin[2];
        origin.x = origin.y = origin.z = 0;
        origin.w = 1;
        SUBMIT_CUT_QUAD(inverse, view, origin, vertices, DESTINATION, 6);
    }
}
#undef ATLAS_TOP
#undef PARTICLES
#undef DESTINATION
