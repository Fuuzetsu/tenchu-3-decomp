#include "capture_samples.inl"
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
