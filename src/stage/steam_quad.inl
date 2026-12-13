        world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
        world.rows[3].y = -effect->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);
        v[0].x = v[2].x = -effect->size[i];
        v[1].x = v[3].x = FLOAT_COMPONENT(effect->size[i]);
        v[0].y = v[1].y = -effect->size[i];
        v[2].y = v[3].y = FLOAT_COMPONENT(effect->size[i]);
        v[0].u = v[2].u = (effect->tile[i] * 32 + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
