Task *PRAYER(ModelLighting *model, int *action)
{
    SkillPrayer *prayer;
    RECORD_MODEL_EFFECT(CODE, model);
    prayer = (SkillPrayer *)createTask(UPDATE, 23000, sizeof(SkillPrayer), LABEL);
    if (prayer) {
        prayer->group = 3;
        prayer->model = model;
        prayer->action = action;
        prayer->initialAction = *action;
        prayer->life = 121;
        prayer->frame = 0;
        prayer->phase = 0;
    }
    GLYPHS(model, prayer->action);
    return prayer;
}

#undef PRAYER
#undef UPDATE
#undef GLYPHS
#undef CODE
#undef LABEL
