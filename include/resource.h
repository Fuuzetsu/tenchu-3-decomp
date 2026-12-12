#pragma once

extern signed char resourceReady;
extern signed char resourceLoadStep;

int readResource(const char *path, void *buffer, int offset, int size, signed char *ready);
void prepareResource(int mode);
