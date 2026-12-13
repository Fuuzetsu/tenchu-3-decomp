    switch (emitter->mode) {
    case EnchantGrowing:
        emitter->radius = (float)(duration - emitter->time);
        break;
    case EnchantSteady:
        emitter->radius = duration;
        break;
    case EnchantFading:
        emitter->radius = (float)emitter->time;
    }
    if ((emitter->mode == EnchantGrowing || emitter->mode == EnchantFading) && emitter->time)
        --emitter->time;
    else {
        emitter->mode = EnchantSteady;
        emitter->time = duration;
    }
    stepEnchantSparks(emitter, &emitter->sparks);
    stepEnchantArcs(emitter, &emitter->arcs);
    if (emitter->inner)
        emitter->inner->radius = emitter->radius * 0.6f;
    if (emitter->outer)
        emitter->outer->radius = emitter->radius * 1.2f;
    drawEnchantment(data);
