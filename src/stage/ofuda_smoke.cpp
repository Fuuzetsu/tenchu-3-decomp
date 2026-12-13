#include "ofuda.h"

void updateOfudaSmoke(FallingOfuda *ofuda, OfudaSmoke *smoke)
{
    int i;
    Vec4 delta;
    for (i = 0; i < 32; ++i) {
        switch (smoke->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 20;
            delta.y = (randomUnit() + -0.7f) * 8;
            delta.z = (randomUnit() + -0.5f) * 20;
            delta.w = 0;
            addVector(&smoke->position[i], &ofuda->position, &delta);
            scaleXYZ(&smoke->velocity[i], &delta, 0.05f);
            smoke->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            smoke->spin[i] = (randomUnit() + -0.5f) * 0.1f;
            smoke->tile[i] = (short)randomBelow(4);
            smoke->size[i] = randomUnit() * 10 + 15;
            smoke->life[i] = (short)randomBelow(30);
            smoke->duration[i] = smoke->life[i];
            smoke->alpha[i] = 0;
            ++smoke->phase[i];
            break;
        case 1:
            addVector(&smoke->position[i], &smoke->position[i], &smoke->velocity[i]);
            smoke->angle[i] = wrapAngle(smoke->angle[i] + smoke->spin[i]);
            if (!(smoke->life[i] % 4))
                smoke->tile[i] = (short)((smoke->tile[i] + 1) & 3);
            smoke->size[i] += 0.2f;
            if (smoke->life[i])
                --smoke->life[i];
            else if (ofuda->life > 20)
                smoke->phase[i] = 0;
            if (smoke->life[i] >= smoke->duration[i] * 2 / 3)
                smoke->alpha[i] = (unsigned char)((smoke->duration[i] - smoke->life[i]) << 3);
            else
                smoke->alpha[i] = (unsigned char)(smoke->life[i] << 2);
            break;
        }
    }
}
