            v[0].x = FLOAT_COMPONENT(effect->corners[i][j].x);
            v[0].y = POOL_Y(effect->corners[i][j].y);
            v[0].z = FLOAT_COMPONENT(effect->corners[i][j].z);
            v[1].x = FLOAT_COMPONENT(effect->position[i].x);
            v[1].y = POOL_Y(effect->position[i].y);
            v[1].z = FLOAT_COMPONENT(effect->position[i].z);
            v[2].x = FLOAT_COMPONENT(effect->position[i].x);
            v[2].y = POOL_Y(effect->position[i].y);
            v[2].z = FLOAT_COMPONENT(effect->position[i].z);
            v[3].x = FLOAT_COMPONENT(effect->position[i].x);
            v[3].y = POOL_Y(effect->position[i].y);
            v[3].z = FLOAT_COMPONENT(effect->position[i].z);
            v[1].x = FLOAT_COMPONENT(effect->corners[i][j].x);
            v[2].z = FLOAT_COMPONENT(effect->corners[i][j].z);
#undef POOL_Y
