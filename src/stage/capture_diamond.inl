// Torches use the requested viewport. Aura2 and TRmir use the full first view.
{
#ifdef FULL_CAPTURE
    enum { viewIndex = 0 };
#endif
    ApiMatrix world, view, projection;
    ApiVector4 point;
    TexturedPoint v[4];
    int i;
    effectProjection(viewIndex, &projection);
    effectView(viewIndex, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1.0f;
    v[0].z = v[1].z = v[2].z = v[3].z = 0.0f;
#ifdef FULL_CAPTURE
    v[0].color = v[1].color = v[2].color = v[3].color = 0x80ffffff;
#endif
#ifdef MIRROR_CAPTURE
    for (i = 0; i < 60; ++i) {
#else
    for (i = 0; i < 8; ++i) {
        if (!effect->phase[i])
            continue;
#endif
        world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
        world.rows[3].y = -effect->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);
#ifdef MIRROR_CAPTURE
        v[0].x = -8;
        v[1].x = 8;
        v[2].x = -8;
        v[3].x = 8;
        v[0].y = -8;
        v[1].y = -8;
        v[2].y = 8;
        v[3].y = 8;
#else
        v[0].x = -effect->size[i];
        v[1].x = 0.0f;
        v[2].x = 0.0f;
        v[3].x = FLOAT_COMPONENT(effect->size[i]);
        v[0].y = 0.0f;
        v[1].y = -effect->size[i];
        v[2].y = FLOAT_COMPONENT(effect->size[i]);
        v[3].y = 0.0f;
#endif
#ifndef FULL_CAPTURE
        v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)effect->alpha[i] << 24) | 0xffffff;
#endif
#include "capture_quad.inl"
    }
}
