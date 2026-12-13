{
#ifdef SPIRAL_LAYER
    float leftU = 32.5f / 256, topV = 0.5f / 256;
#else
    float leftU = 224.5f / 256, topV = 64.5f / 256;
#endif
    float rightU = leftU + 31.0f / 256, bottomV = topV + 31.0f / 256;
    ApiMatrix view, world;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    enum { count = sizeof(layer->distance) / sizeof(float) };
    for (int i = 0; i < count; ++i) {
        short alpha = (short)truncateFloat(layer->alpha * (1 - layer->distance[i]));
        unsigned color = toARGB((unsigned(alpha) << 24) | (light->color & 0xffffff));
#ifdef SPIRAL_LAYER
        float radius = FLOAT_COMPONENT(layer->radius[i]);
#else
        float radius = light->nearRadius * 2.5f + light->nearRadius * layer->ratio * layer->distance[i];
#endif
        TexturedPoint vertices[4];
        vertices[0].set(-radius, radius, 0, color, leftU, topV);
        vertices[1].set(radius, radius, 0, color, rightU, topV);
        vertices[2].set(-radius, -radius, 0, color, leftU, bottomV);
        vertices[3].set(radius, -radius, 0, color, rightU, bottomV);
#ifdef SPIRAL_LAYER
        Vec4 center, offset;
        center.x = light->axis.x * layer->distance[i] + light->origin.x;
        center.y = light->axis.y * layer->distance[i] + light->origin.y;
        center.z = light->axis.z * layer->distance[i] + light->origin.z;
        center.w = 1;
        offset.x = sine(layer->angle[i]) * layer->radius[i];
        offset.y = 0;
        offset.z = cosine(layer->angle[i]) * layer->radius[i];
        offset.w = 0;
        orientEffectPoint(&center, &center, &offset, &light->axis);
        world.rows[3].x = FLOAT_COMPONENT(center.x);
        world.rows[3].y = -center.y;
        world.rows[3].z = FLOAT_COMPONENT(center.z);
        ApiVector4 point;
#else
        ApiVector4 point;
        point.x = light->axis.x * layer->distance[i] + light->origin.x;
        point.y = light->axis.y * layer->distance[i] + light->origin.y;
        point.z = light->axis.z * layer->distance[i] + light->origin.z;
        world.rows[3].x = point[0];
        world.rows[3].y = -point[1];
        world.rows[3].z = point[2];
        point.x = point.y = point.z = 0;
#endif
        CLIP_SPOT_FACE();
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(point.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(vertices, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
