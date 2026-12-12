#include "task.h"
#include "block_pool.h"
#include "linkage.h"

DATA_SECTION int taskCount = 0;
DATA_SECTION Task *taskHead = 0;
DATA_SECTION Task *runningTask = 0;
DATA_SECTION short suspendGameplay = 0;
DATA_SECTION short suspendActors = 0;
DATA_SECTION int freezeTasks = 0;

extern unsigned repeatButtons[];

void idleTask(void *data)
{
    Task *task = (Task *)data;
    (void)task;
}

int initTasks()
{
    Task *tail;
    taskCount = 0;
    setActorSuspension(0);
    setGameplaySuspension(0);
    taskHead = allocateTask(idleTask, -32768, sizeof(Task), "HEADER");
    taskHead->group = 0;
    taskHead->prev = 0;
    tail = allocateTask(idleTask, 32767, sizeof(Task), "FOOTER");
    tail->group = 0;
    taskHead->next = tail;
    tail->prev = taskHead;
    tail->next = 0;
    freezeTasks = 0;
    return 0;
}

Task *allocateTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    Task *current = 0;
    int i;
    const char *label;
    resourcePool.allocate((void **)&current, size);
    current->update = callback;
    current->alternate = 0;
    current->priority = priority;
    current->taskFlags = TaskActive;
    current->size = size;
    current->group = 2;
    label = name;
    for (i = 0; i < 4; ++i) {
        current->name[i] = *label;
        if (current->name[i])
            ++label;
    }
    current->name[4] = 0;
    ++taskCount;
    return current;
}

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    Task *current = allocateTask(callback, priority, size, name);
    Task *before = taskHead;
    Task *next;
    while (1) {
        next = before->next;
        if (priority <= next->priority) {
            current->next = next;
            current->prev = before;
            before->next = current;
            next->prev = current;
            break;
        }
        before = next;
    }
    return current;
}

void unlinkTask(Task *task)
{
    Task *previous = task->prev;
    Task *next = task->next;
    previous->next = next;
    next->prev = previous;
    resourcePool.release((void **)&task);
    --taskCount;
}

void destroyTask(Task *task)
{
    task->taskFlags &= ~TaskActive;
}

void updateTaskPriority(Task *task)
{
    Task *previous = task->prev;
    Task *oldRight = task->next;
    Task *newPrev, *newNext;
    if (task->priority > task->nextPriority) {
        if (task->prev->priority <= task->nextPriority) {
            task->priority = task->nextPriority;
            return;
        }
        previous->next = oldRight;
        oldRight->prev = previous;
        newPrev = task->prev;
        while (1) {
            if (newPrev->priority <= task->nextPriority) {
                newNext = newPrev->next;
                newPrev->next = task;
                task->prev = newPrev;
                task->next = newNext;
                newNext->prev = task;
                task->priority = task->nextPriority;
                return;
            }
            newPrev = newPrev->prev;
        }
    } else {
        if (task->next->priority >= task->nextPriority) {
            task->priority = task->nextPriority;
            return;
        }
        previous->next = oldRight;
        oldRight->prev = previous;
        newNext = task->next;
        while (1) {
            if (newNext->priority >= task->nextPriority) {
                newPrev = newNext->prev;
                newNext->prev = task;
                newPrev->next = task;
                task->next = newNext;
                task->prev = newPrev;
                task->priority = task->nextPriority;
                return;
            }
            newNext = newNext->next;
        }
    }
}

int runTasks(int alternate)
{
    Task *current = taskHead->next;
    TaskCallback function;
    Task *inactive;

    while (current) {
        if (current->taskFlags & ChangePriority) {
            current->taskFlags &= ~ChangePriority;
            updateTaskPriority(current);
        }
        current = current->next;
    }
    if (freezeTasks && (repeatButtons[0] & 0x20))
        freezeTasks = 0;

    current = taskHead;
    while (current) {
        if (current->taskFlags & TaskActive) {
            if (alternate) {
                function = current->alternate;
            } else if (!suspendActors) {
                if (freezeTasks) {
                    if (current->group >= 2)
                        function = current->alternate;
                    else
                        function = current->update;
                } else if (suspendGameplay) {
                    if (current->group >= 16) {
                        if (current->group == 128)
                            function = current->update;
                        else
                            function = current->alternate;
                    } else {
                        function = current->update;
                    }
                } else {
                    function = current->update;
                }
            } else {
                if (current->group >= 16)
                    function = current->alternate;
                else
                    function = current->update;
            }

            if (function) {
                runningTask = current;
                function(current);
            }
            current = current->next;
        } else {
            inactive = current;
            current = inactive->next;
            unlinkTask(inactive);
        }
    }
    return 0;
}

void setActorSuspension(short value)
{
    suspendActors = value;
}

void setGameplaySuspension(short value)
{
    suspendGameplay = value;
}

short gameplaySuspended()
{
    return suspendGameplay;
}
