#include "stack_check.h"
#include "resource.h"
#include "file_queue.h"
#include "linkage.h"

extern "C" int sprintf(char *out, const char *format, ...);
extern "C" char *strcat(char *out, const char *suffix);
extern "C" unsigned strlen(const char *text);

DATA_SECTION char mediaRoot[512] = "D:\\Media\\";
DATA_SECTION int resourceRequests[8] = {0};
DATA_SECTION signed char *completionFlags[8] = {0};

void initResourceReads(int unused1, int unused2, int unused3)
{
    for (int i = 0; i < 8; ++i)
        resourceRequests[i] = -1;
}

void pollResourceReads()
{
    for (int i = 0; i < 8; ++i) {
        if (resourceRequests[i] != -1 && fileQueue.poll(resourceRequests[i]) > 0) {
            resourceRequests[i] = -1;
            *completionFlags[i] = 1;
        }
    }
}

int freeResourceSlot();

// Paths in the game tables still end with the ISO 9660 version suffix ";1".
#define RESOURCE_PATH(dest, suffix)         \
    sprintf(dest, "%s%s", mediaRoot, "k2"); \
    strcat(dest, suffix);                   \
    dest[strlen(dest) - 2] = 0

int readResourceFile(const char *path, void *buffer, int size, signed char *ready)
{
    STACK_COOKIE;
    int slot = freeResourceSlot();
    char filename[512];
    RESOURCE_PATH(filename, path);
    resourceRequests[slot] = fileQueue.enqueue(ReadExisting, filename, &buffer, size, 0);
    completionFlags[slot] = ready;
    *ready = 0;
    RETURN_CHECKED(1);
}

int freeResourceSlot()
{
    for (int i = 0; i < 8; ++i) {
        if (resourceRequests[i] == -1)
            return i;
    }
    return -1;
}

int allocateResource(const char *path, void **buffer, int offset, int size, signed char *ready)
{
    STACK_COOKIE;
    int slot = freeResourceSlot();
    char filename[512];
    RESOURCE_PATH(filename, path);
    resourceRequests[slot] = fileQueue.enqueue(AllocateReadExisting, filename, buffer, size, offset);
    completionFlags[slot] = ready;
    *ready = 0;
    RETURN_CHECKED(1);
}

int readResource(const char *path, void *buffer, int offset, int size, signed char *ready)
{
    STACK_COOKIE;
    int slot = freeResourceSlot();
    char filename[512];
    RESOURCE_PATH(filename, path);
    resourceRequests[slot] = fileQueue.enqueue(ReadExisting, filename, &buffer, size, offset);
    completionFlags[slot] = ready;
    *ready = 0;
    RETURN_CHECKED(1);
}
