#include "application.h"
#include "file_queue.h"
#include "movie.h"
#include "save_task.h"
#include "stage_resources.h"

extern "C" void *memset(void *out, int value, unsigned bytes);
extern "C" unsigned __stdcall XLaunchNewImage(const char *path, LaunchData *data);

int launchDashboard(int reason)
{
    releaseStartupResources();
    closeMovie();
    fileQueue.shutdown();
    switch (launchType) {
    case 0: {
        LaunchData data;
        memset(&data, 0, sizeof(data));
        data.reason = reason;
        if (data.reason == 2) {
            data.context = 0;
            data.target = 'U';
            data.parameter = 3;
        }
        XLaunchNewImage(0, &data);
        break;
    }
    case 2:
    case 3:
    case 4: {
        LaunchData data;
        memset(&data, 0, sizeof(data));
        data.reason = reason;
        if (data.reason == 2) {
            data.context = 0;
            data.target = 'U';
            data.parameter = 3;
        }
        XLaunchNewImage(0, &data);
        break;
    }
    }
    return (int)0x80004005;
}
