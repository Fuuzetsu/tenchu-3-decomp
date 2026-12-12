#pragma once

typedef void (*TaskCallback)(void *);

enum TaskFlags {
    ChangePriority = 0x4000,
    TaskActive = 0x8000
};

struct Task {
    TaskCallback update;
    TaskCallback alternate;
    short priority;
    unsigned short taskFlags;
    Task *prev, *next;
    unsigned size;
    short nextPriority;
    unsigned char group;
    char name[5];
};

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name);
void destroyTask(Task *task);

extern int taskCount;
extern Task *taskHead;
extern Task *runningTask;
extern short suspendGameplay;
extern short suspendActors;
extern int freezeTasks;

void emptyTask(void *data);
void idleTask(void *data);
int initTasks();
Task *allocateTask(TaskCallback callback, short priority, unsigned size, const char *name);
void unlinkTask(Task *task);
void updateTaskPriority(Task *task);
int runTasks(int alternate);
void setActorSuspension(short value);
void setGameplaySuspension(short value);
short gameplaySuspended();

extern short actorPauseCount;
void pauseActors();
void resumeActors();
short actorPauses();
