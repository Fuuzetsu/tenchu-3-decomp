#ifndef ARC_RADIUS
#define ARC_RADIUS 16
#endif
        enum { pointCount = sizeof(bolt->point[0]) / sizeof(Vec4) };
        test = ApiVector4(0, 0, 0, 1);
#ifndef SHARED_ARC_INDICES
        int sample, drawn;
#endif
        for (sample = 0; sample < pointCount; ++sample) {
            test.x += bolt->point[slot][sample].x;
            test.y += -bolt->point[slot][sample].y;
            test.z += bolt->point[slot][sample].z;
        }
        test /= pointCount;
        test.w = 1;
        world.rows[3].x = FLOAT_COMPONENT(test.x);
        world.rows[3].y = FLOAT_COMPONENT(test.y);
        world.rows[3].z = FLOAT_COMPONENT(test.z);
        beginEffect(screen);
#ifdef ADDITIVE_ARCS
        if (slot < ADDITIVE_ARCS)
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
        else
            appendEffectWord(EFFECT_ADDRESS(subtractTextureQuads));
#else
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
#endif
        appendEffectFloat(0);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        drawn = 0;
        for (sample = 0; sample < pointCount; ++sample) {
            face[0].x = -test.x + bolt->point[slot][sample].x - ARC_RADIUS;
            face[1].x = -test.x + bolt->point[slot][sample].x + ARC_RADIUS;
            face[2].x = -test.x + bolt->point[slot][sample].x - ARC_RADIUS;
            face[3].x = -test.x + bolt->point[slot][sample].x + ARC_RADIUS;
            face[0].y = -test.y + -bolt->point[slot][sample].y - ARC_RADIUS;
            face[1].y = -test.y + -bolt->point[slot][sample].y - ARC_RADIUS;
            face[2].y = -test.y + -bolt->point[slot][sample].y + ARC_RADIUS;
            face[3].y = -test.y + -bolt->point[slot][sample].y + ARC_RADIUS;
            face[0].z = -test.z + bolt->point[slot][sample].z;
            face[1].z = -test.z + bolt->point[slot][sample].z;
            face[2].z = -test.z + bolt->point[slot][sample].z;
            face[3].z = -test.z + bolt->point[slot][sample].z;
#ifdef CLIP_ARC_POINTS
            CLIP_ARC_POINTS(face);
#endif
            APPEND_WORLD_VERTEX(face[0]);
            APPEND_WORLD_VERTEX(face[1]);
            APPEND_WORLD_VERTEX(face[3]);
            APPEND_WORLD_VERTEX(face[2]);
            ++drawn;
        }
        appendEffectWord(drawn);
        endEffect();
#undef ARC_RADIUS
#undef CLIP_ARC_POINTS
