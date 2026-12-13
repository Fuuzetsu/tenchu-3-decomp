#include "result_task.h"
#include "stage.h"

ResultTask *openResults(unsigned *choice, int mode)
{
    ResultTask *task;
    if (currentStage == 28)
        task = (ResultTask *)createTask(updateStage28Results, 30000, sizeof(ResultTask), "rslt ");
    else
        task = (ResultTask *)createTask(updateResults, 30000, sizeof(ResultTask), "rslt ");
    task->phase = 0;
    task->choice = choice;
    task->mode = mode;
    return task;
}
