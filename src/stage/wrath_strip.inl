// Draw one strip per path. The two vertices at each end are spread
// along X for the rising bolts and along Y for the shorter arcs.
{
    ApiMatrix view, world;
    TexturedPoint v[4];
    int bolt, numQuads, edge;
    unsigned char fade[2];
    effectView(screen, &view);
    apiIdentity(&world);
    v[0].u = v[2].u = 64.5f / 256;
    v[1].u = v[3].u = 95.5f / 256;
    v[0].v = v[1].v = 144.5f / 256;
    v[2].v = v[3].v = 159.5f / 256;
    for (bolt = 0; bolt < PATHS; ++bolt) {
#ifdef VERTICAL
        if (!paths->phase[bolt])
            continue;
        if (!paths->life[bolt])
            continue;
#endif
        BEGIN_LIGHTNING();
        numQuads = 0;
        for (edge = 0; edge < SAMPLES - 1; ++edge) {
#ifdef VERTICAL
            v[0].x = paths->point[bolt][edge].x - paths->width[bolt][edge];
            v[1].x = paths->point[bolt][edge].x + paths->width[bolt][edge];
            v[2].x = paths->point[bolt][edge + 1].x - paths->width[bolt][edge + 1];
            v[3].x = paths->point[bolt][edge + 1].x + paths->width[bolt][edge + 1];
            v[0].y = -paths->point[bolt][edge].y;
            v[1].y = -paths->point[bolt][edge].y;
            v[2].y = -paths->point[bolt][edge + 1].y;
            v[3].y = -paths->point[bolt][edge + 1].y;
#else
            v[0].x = FLOAT_COMPONENT(paths->point[bolt][edge].x);
            v[1].x = FLOAT_COMPONENT(paths->point[bolt][edge].x);
            v[2].x = FLOAT_COMPONENT(paths->point[bolt][edge + 1].x);
            v[3].x = FLOAT_COMPONENT(paths->point[bolt][edge + 1].x);
            v[0].y = -paths->point[bolt][edge].y - paths->width[bolt][edge];
            v[1].y = -paths->point[bolt][edge].y + paths->width[bolt][edge];
            v[2].y = -paths->point[bolt][edge + 1].y - paths->width[bolt][edge + 1];
            v[3].y = -paths->point[bolt][edge + 1].y + paths->width[bolt][edge + 1];
#endif
            v[0].z = FLOAT_COMPONENT(paths->point[bolt][edge].z);
            v[1].z = FLOAT_COMPONENT(paths->point[bolt][edge].z);
            v[2].z = FLOAT_COMPONENT(paths->point[bolt][edge + 1].z);
            v[3].z = FLOAT_COMPONENT(paths->point[bolt][edge + 1].z);
#ifdef VERTICAL
            fade[0] = (unsigned char)((SAMPLES - edge) * 20);
            fade[1] = (unsigned char)((SAMPLES - edge - 1) * 20);
#else
            if (!paths->delay[bolt]) {
                fade[0] = (unsigned char)((SAMPLES - edge) * 10);
                fade[1] = (unsigned char)((SAMPLES - edge - 1) * 10);
            } else {
                fade[0] = (unsigned char)(paths->delay[bolt] * 5);
                fade[1] = (unsigned char)((paths->delay[bolt] - 1) * 5);
            }
#endif
            v[0].color = v[1].color = WRATH_COLOR(fade[0], cast->color);
            v[2].color = v[3].color = WRATH_COLOR(fade[1], cast->color);
            LIGHTNING_QUAD();
            ++numQuads;
        }
        appendEffectWord(numQuads);
        endEffect();
    }
}
