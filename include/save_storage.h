#pragma once

#include "file_api.h"

extern const unsigned short *saveName;
extern const char *saveSuffix;

extern "C" {
unsigned __stdcall XCreateSaveGame(const char *root, const unsigned short *name, unsigned mode,
                                  unsigned flags, char *directory, unsigned size);
unsigned __stdcall XDeleteSaveGame(const char *root, const unsigned short *name);
int __stdcall GetDiskFreeSpaceExA(const char *path, unsigned long long *available,
                                 unsigned long long *total, unsigned long long *free);
unsigned __stdcall XCalculateSignatureGetSize(unsigned flags);
int __stdcall XCalculateSignatureBegin(unsigned flags);
unsigned __stdcall XCalculateSignatureUpdate(int handle, const void *bytes, unsigned length);
unsigned __stdcall XCalculateSignatureEnd(int handle, void *result);
unsigned __stdcall GetLastError();
}
