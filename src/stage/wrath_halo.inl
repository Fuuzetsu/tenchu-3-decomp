// The second pass uses one billboard per point, relative to a shared
// center so all the quads on a path can use one world transform.
{
    ApiMatrix view, world;
    ApiVector4 center;
    TexturedPoint v[4];
    int bolt;
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].u = v[2].u = 224.5f / 256;
    v[1].u = v[3].u = 255.5f / 256;
    v[0].v = v[1].v = 64.5f / 256;
    v[2].v = v[3].v = 95.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color = WRATH_COLOR(6, cast->color);
    for (bolt = 0; bolt < PATHS; ++bolt) {
        int segment, drawn;
#ifdef VERTICAL
        if (!paths->phase[bolt])
            continue;
        if (!paths->life[bolt])
            continue;
#endif
        center = ApiVector4(0, 0, 0, 1);
        for (segment = 0; segment < SAMPLES; ++segment) {
            center.x += paths->point[bolt][segment].x;
            center.y += -paths->point[bolt][segment].y;
            center.z += paths->point[bolt][segment].z;
        }
        center /= SAMPLES;
        center.w = 1;
        world.rows[3].x = FLOAT_COMPONENT(center.x);
        world.rows[3].y = FLOAT_COMPONENT(center.y);
        world.rows[3].z = FLOAT_COMPONENT(center.z);
        BEGIN_LIGHTNING();
        drawn = 0;
        for (segment = 0; segment < SAMPLES; ++segment) {
            v[0].x = -center.x + paths->point[bolt][segment].x - SIZE;
            v[1].x = -center.x + paths->point[bolt][segment].x + SIZE;
            v[2].x = -center.x + paths->point[bolt][segment].x - SIZE;
            v[3].x = -center.x + paths->point[bolt][segment].x + SIZE;
            v[0].y = -center.y + -paths->point[bolt][segment].y - SIZE;
            v[1].y = -center.y + -paths->point[bolt][segment].y - SIZE;
            v[2].y = -center.y + -paths->point[bolt][segment].y + SIZE;
            v[3].y = -center.y + -paths->point[bolt][segment].y + SIZE;
            v[0].z = -center.z + paths->point[bolt][segment].z;
            v[1].z = -center.z + paths->point[bolt][segment].z;
            v[2].z = -center.z + paths->point[bolt][segment].z;
            v[3].z = -center.z + paths->point[bolt][segment].z;
            LIGHTNING_QUAD();
            ++drawn;
        }
        appendEffectWord(drawn);
        endEffect();
    }
}
