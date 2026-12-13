#pragma once

// Platform imports called by the game's synchronous and threaded loaders.
enum {
    InvalidHandle = -1, WaitForever = -1,
    ShareRead = 1, ShareAll = 7,
    OpenExisting = 3, OpenAlways = 4,
    SequentialScan = 0x08000000, FromStart = 0
};
const unsigned ReadAccess = 0x80000000;
const unsigned ReadWriteAccess = 0xc0000000;

struct FindData {
    unsigned char attributesAndTimes[44];
    char name[260];
    char alternateName[14];
    unsigned char padding[2];
};

extern "C" {
int __stdcall FindFirstFileA(const char *pattern, FindData *result);
int __stdcall FindNextFileA(int search, FindData *result);
int __stdcall DeleteFileA(const char *name);
int __stdcall CreateEventA(void *attributes, int manualReset, int initialState, const char *name);
int __stdcall SetEvent(int event);
int __stdcall ResetEvent(int event);
unsigned __stdcall WaitForSingleObject(int handle, unsigned millis);
int __stdcall CreateThread(void *attributes, unsigned stack, unsigned (__stdcall *entry)(void *),
                           void *param, unsigned flags, unsigned *id);
void __stdcall ExitThread(unsigned status);
int __stdcall CreateFileA(const char *path, unsigned access, unsigned share, void *attributes,
                          unsigned disposition, unsigned flags, int templateFile);
int __stdcall CloseHandle(int handle);
unsigned __stdcall GetFileSize(int file, unsigned *high);
unsigned __stdcall SetFilePointer(int file, int delta, int *high, unsigned origin);
int __stdcall SetEndOfFile(int file);
int __stdcall ReadFile(int file, void *buffer, unsigned size, unsigned *count, void *overlapped);
int __stdcall WriteFile(int file, const void *buffer, unsigned size, unsigned *count, void *overlapped);
}
