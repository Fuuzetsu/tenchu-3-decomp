#include "legacy_files.h"
#include "linkage.h"
#include "media_archive.h"

DATA_SECTION signed char legacyArchiveOpen = 0;
DATA_SECTION MediaArchive legacyArchive;

unsigned char *readLegacyFile(const char *filename)
{
    if (!legacyArchiveOpen) {
        legacyArchive.open("D:\\media\\i.con");
        legacyArchiveOpen = 1;
    }
    return (unsigned char *)legacyArchive.readNow(filename, 0);
}
