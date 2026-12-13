Task *CREATE(ModelLighting *model, int *action)
{
    SkillGlyphs *marks = (SkillGlyphs *)createTask(UPDATE, 23000, sizeof(SkillGlyphs), LABEL);
    int i;
    if (marks) {
        marks->alternate = drawSkillGlyphs;
        marks->group = 3;
        marks->model = model;
        marks->action = action;
        marks->initialAction = *action;
        for (i = 0; i < 9; ++i)
            marks->phase[i] = 0;
        marks->life = 151;
        marks->frame = 0;
    }
    return marks;
}

void UPDATE(void *task)
{
    SkillGlyphs *marks = (SkillGlyphs *)task;
    int i;
    if ((stageSignals & EndStage) || !marks->life || *marks->action != marks->initialAction) {
        destroyTask((Task *)task);
        return;
    }
    for (i = 0; i < 9; ++i) {
        switch (marks->phase[i]) {
        case 0:
            if (marks->frame >= skillGlyphFrames[i])
                ++marks->phase[i];
            break;
        case 1:
            jointPosition(&marks->position[i], marks->model, JOINT);
            marks->size[i] = 10;
            marks->remaining[i] = 30;
            marks->alpha[i] = (unsigned char)(marks->remaining[i] * BRIGHTNESS);
            ++marks->phase[i];
            break;
        case 2:
            marks->alpha[i] = (unsigned char)(marks->remaining[i] * BRIGHTNESS);
            if (marks->remaining[i])
                --marks->remaining[i];
            break;
        }
    }
    if (marks->life) {
        --marks->life;
        ++marks->frame;
    }
    drawSkillGlyphs(task);
}

#undef CREATE
#undef UPDATE
#undef LABEL
#undef JOINT
#undef BRIGHTNESS
