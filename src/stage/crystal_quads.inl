    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].x = FLOAT_COMPONENT(GLINT(position).x);
    world.rows[3].y = -GLINT(position).y;
    world.rows[3].z = FLOAT_COMPONENT(GLINT(position).z);
    world.rows[3].w = 1;
    v[0].x = v[2].x = -GLINT(core);
    v[1].x = v[3].x = FLOAT_COMPONENT(GLINT(core));
    v[0].y = v[1].y = -GLINT(core);
    v[2].y = v[3].y = FLOAT_COMPONENT(GLINT(core));
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 128.5f / 256;
    v[1].u = v[3].u = 159.5f / 256;
#ifdef GROUND_GLINT
    v[0].v = v[1].v = 64.5f / 256;
    v[2].v = v[3].v = 95.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x1a9676bc;
#endif
    EMIT_CUT_QUAD(world, view, point, v, BlendOne, 4, SKIP_GLINT);

    v[0].x = -cosine(GLINT(angle)) * GLINT(rays);
    v[0].y = -sine(GLINT(angle)) * GLINT(rays);
    v[1].x = sine(GLINT(angle)) * GLINT(rays);
    v[1].y = -cosine(GLINT(angle)) * GLINT(rays);
    v[2].x = -sine(GLINT(angle)) * GLINT(rays);
    v[2].y = cosine(GLINT(angle)) * GLINT(rays);
    v[3].x = cosine(GLINT(angle)) * GLINT(rays);
    v[3].y = sine(GLINT(angle)) * GLINT(rays);
    v[0].u = v[2].u = 160.5f / 256;
    v[1].u = v[3].u = 191.5f / 256;
    // The second pass transforms the point left by the first.
    EMIT_CUT_QUAD(world, view, point, v, BlendOne, 4, SKIP_GLINT);
#undef GLINT
#undef GROUND_GLINT
#undef SKIP_GLINT
