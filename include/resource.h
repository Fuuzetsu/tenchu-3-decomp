#pragma once

extern signed char resourceReady;
extern signed char resourceLoadStep;

int readResource(const char *path, void *buffer, int offset, int size, signed char *ready);
void prepareResource(int mode);

extern char mediaRoot[512];

void initResourceReads(int unused1, int unused2, int unused3);
void pollResourceReads();
int readResourceFile(const char *path, void *buffer, int size, signed char *ready);
int allocateResource(const char *path, void **buffer, int offset, int size, signed char *ready, int unused);

struct FileReadTask;
FileReadTask *startFileRead(const char *path, void *buffer, int size, unsigned char *done);
void *allocateFileBuffer(int alignment, unsigned size);
void freeFileBuffer(void *buffer);
