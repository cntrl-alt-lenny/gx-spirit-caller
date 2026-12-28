#include "../game/buddy_service.h"

typedef struct {
    int _f0;
    GpConnection **owner; /* +0x4 */
} State;

extern State *gDwcFriends;
extern int DwcLogin_IsLoggedIn(void);
extern int Gp_SetStatus(GpConnection **self, int mode, char *first, char *second);

int DwcFriends_SetPresence(int status, char *statusString, char *locationString) {
    if (gDwcFriends == 0 || DwcLogin_IsLoggedIn() == 0) {
        return 0;
    }
    if (status == -1) {
        status = (*gDwcFriends->owner)->status;
    }
    if (statusString == 0) {
        statusString = (*gDwcFriends->owner)->statusString;
    }
    if (locationString == 0) {
        locationString = (*gDwcFriends->owner)->locationString;
    }
    return Gp_SetStatus(gDwcFriends->owner, status, statusString, locationString);
}
