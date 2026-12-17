    ApiMatrix world, view, projection;
    ApiVector4 point;
    TexturedPoint v[4];
    effectProjection(viewIndex, &projection);
    effectView(viewIndex, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x80ffffff;
    for (int i = 0; i < HAZE_COUNT; ++i) {
        if (!mist->phase[i])
            continue;
        world.rows[3].x = FLOAT_COMPONENT(mist->position[i].x);
        world.rows[3].y = -mist->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(mist->position[i].z);
        v[0].x = -mist->radius[i];
        v[1].x = 0;
        v[2].x = 0;
        v[3].x = FLOAT_COMPONENT(mist->radius[i]);
        v[0].y = 0;
        v[1].y = -mist->radius[i];
        v[2].y = FLOAT_COMPONENT(mist->radius[i]);
        v[3].y = 0;
#include "capture_quad.inl"
    }
#undef HAZE_COUNT
