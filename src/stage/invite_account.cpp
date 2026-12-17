#include "friends.h"
#include "debug_text.h"
#include "linkage.h"

extern "C" char *strcpy(char *dest, const char *src);
extern "C" int sprintf(char *dest, const char *format, ...);
extern "C" unsigned wcstombs(char *out, const unsigned short *in, unsigned size);

DATA_SECTION SessionUser selectedFriend = {};
DATA_SECTION int invitePending = 0;
DATA_SECTION char inviteAccountName[16] = {};
DATA_SECTION char lastInviteTitle[1000] = {};
DATA_SECTION int haveInviteTitle = 0;

int accountNoticePending()
{
    return invitePending;
}

void queryOnlineState()
{
    XOnlineStartup(0);
    int status = XOnlineFriendsGetAcceptedGameInvite(&acceptedInvite);
    invitePending = status == 0;
    XOnlineCleanup();
}

void drawAccountName(int x, int y)
{
    drawTextAtDepth(x, y / 2, 0x8ffffff, inviteAccountName, 3, 0x80326480);
}

void findAccountName()
{
    int count;
    SessionAccount accounts[16];
    XOnlineStartup(0);
    XGetDevices(&storageDeviceType);
    while (XGetDeviceEnumerationStatus() == 1) {
    }
    XOnlineGetUsers(accounts, &count);
    inviteAccountName[0] = 0;
    for (int i = 0; i < count; ++i) {
        if (acceptedInvite.recipient.id == accounts[i].user.id &&
            (acceptedInvite.recipient.flags & 3) == (accounts[i].user.flags & 3)) {
            strcpy(inviteAccountName, accounts[i].name);
            break;
        }
    }
    XOnlineCleanup();
}

void getInviteTitle(char *out)
{
    int platformLanguage = 1;
    char narrow[1000];
    unsigned short wide[1000];
    narrow[0] = 0;
    XOnlineGetTitleName(friends[findInviteSender(selectedFriend)].invitedTitle,
                        platformLanguage, 1000, wide);
    wcstombs(narrow, wide, 1000);
    if (narrow[0]) {
        sprintf(out, "%s.", narrow);
        haveInviteTitle = 1;
        strcpy(lastInviteTitle, narrow);
    } else {
        sprintf(out, "%s", narrow);
    }
    if (haveInviteTitle)
        strcpy(out, lastInviteTitle);
}
