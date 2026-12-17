#include "friends.h"

#if defined(_MSC_VER) && !defined(_NATIVE_WCHAR_T_DEFINED)
typedef unsigned short wchar_t;
#endif

extern "C" int swprintf(wchar_t *out, const wchar_t *format, ...);
extern "C" int __stdcall XOnlineFeedbackSubmit(unsigned port, SessionUser user, int category,
                                               wchar_t **name, void *event, void **handle);

int submitPlayerFeedback(int index, int category, void **handle)
{
    int codes[] = {5, 6, 0, 1, 3, 4, 2};
    wchar_t name[32];
    wchar_t *target;
    swprintf(name, L"%S", recentPlayers[index].name);
    target = name;
    return XOnlineFeedbackSubmit(onlinePort, recentPlayers[index].user,
                                 codes[category], &target, 0, handle);
}
