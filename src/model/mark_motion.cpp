#include "model_motion.h"

// The console sets the processed bit but leaves offsets relative.
void markMotionBank(unsigned char *bank)
{
    if (!(*(unsigned *)bank & 0x80000000)) {
        *(unsigned *)bank |= 0x80000000;
        unsigned char *base = bank;
        unsigned entries = ((unsigned *)bank)[1];
    }
}
