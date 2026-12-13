#include "blood_effects.h"
#include "linkage.h"

DATA_SECTION BloodMarks *bloodMarks = 0;

void createBloodMarks()
{
    BloodMarks *marks = 0;
    int i;
    marks = (BloodMarks *)createTask(updateBloodMarks, 9299, sizeof(BloodMarks), "kabeti");
    if (marks) {
        marks->alternate = drawBloodMarks;
        marks->group = 17;
        for (i = 0; i < 32; ++i)
            marks->active[i] = 0;
        marks->latest = 0;
    }
    bloodMarks = marks;
}

void updateBloodMarks(void *task)
{
    BloodMarks *marks = (BloodMarks *)task;
    int i;
    if (stageSignals & EndStage) {
        bloodMarks = 0;
        destroyTask((Task *)task);
        return;
    }
    for (i = 0; i < 32; ++i) {
        if (marks->active[i]) {
            stepBloodMark(marks, &marks->mark[i]);
            if (!marks->mark[i].life)
                marks->active[i] = 0;
        }
    }
    drawBloodMarks(task);
}

void drawBloodMarks(void *task)
{
    BloodMarks *marks = (BloodMarks *)task;
    int i;
    for (i = 0; i < 32; ++i) {
        if (marks->active[i])
            drawBloodMark(marks, &marks->mark[i]);
    }
}

void addBloodMark(const Vec4 *point, const Vec4 *normal, float ground, short surface)
{
    BloodMarks *marks = bloodMarks;
    int i;
    if (bloodEffectMode() != 1)
        return;
    if (!marks)
        return;
    i = (marks->latest + 1) & 31;
    marks->active[i] = 1;
    marks->latest = i;
    copyVector(&marks->mark[i].position, point);
    copyVector(&marks->mark[i].normal, normal);
    marks->mark[i].ground = ground;
    marks->mark[i].surface = surface;
    marks->mark[i].phase = 0;
    marks->mark[i].life = 2500;
}
