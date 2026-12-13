// Project four corners into the captured frame and jitter each sample.
#ifndef FULL_CAPTURE
        float divisor = gameFlags & SplitScreen ? 2.0f : 1.0f;
        int half = viewIndex;
        if (onlineSessionActive()) {
            divisor = 1.0f;
            half = 0;
        }
#endif
        for (int j = 0; j < 4; ++j) {
            point.x = FLOAT_COMPONENT(v[j].x);
            point.y = FLOAT_COMPONENT(v[j].y);
            point.z = FLOAT_COMPONENT(v[j].z);
            point.w = 1.0f;
            apiTransform4(&point, &point, &world);
            apiTransform4(&point, &point, &view);
            apiTransform4(&point, &point, &projection);
            if (point.w != 0.0f) {
                point.x /= point.w;
                point.y /= point.w;
            }
#ifdef FULL_CAPTURE
            point.x = captureWidth / 4.0f * point.x + captureWidth / 4.0f;
#else
            point.x = captureWidth / 4.0f * point.x + captureWidth / 4.0f + half * (captureWidth / 2.0f);
#endif
            point.y = -(captureHeight / 2.0f) * point.y + captureHeight / 2.0f;
#ifdef FULL_CAPTURE
            v[j].u = ((randomUnit() + (-0.5f)) * 10.0f + point.x) * 2.0f;
#else
            v[j].u = ((randomUnit() + (-0.5f)) * 10.0f + point.x) * 2.0f / divisor;
#endif
            v[j].v = (randomUnit() + (-0.5f)) * 10.0f + point.y;
#ifndef UNCLAMPED_CAPTURE
            if (v[j].u < 0.0f)
                v[j].u = 0.0f;
            else if (v[j].u > captureWidth)
                v[j].u = captureWidth;
            if (v[j].v < 0.0f)
                v[j].v = 0.0f;
            else if (v[j].v > captureHeight)
                v[j].v = captureHeight;
#endif
        }
        point = ApiVector4(0, 0, 0, 1);
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        if (rejectEffect(viewIndex, point))
            continue;
        beginEffect(viewIndex);
        appendEffectWord(EFFECT_ADDRESS(drawCaptureQuad));
        appendEffectFloat(point.z);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
