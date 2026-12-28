#include "../game/buddy_service.h"

typedef struct {
    int _f0;
    GpConnection **owner; /* +0x4 */
} State;

extern State *gDwcFriends;
extern int DwcLogin_IsLoggedIn(void);
extern int Gp_SetStatus(GpConnection **self, int mode, char *first, char *second);

int DwcFriends_SetPresence(int id, char *a, char *b) {
    if (gDwcFriends == 0 || DwcLogin_IsLoggedIn() == 0) {
        return 0;
    }
    if (id == -1) {
        id = (*gDwcFriends->owner)->status;
    }
    if (a == 0) {
        a = (*gDwcFriends->owner)->statusString;
    }
    if (b == 0) {
        b = (*gDwcFriends->owner)->locationString;
    }
    return Gp_SetStatus(gDwcFriends->owner, id, a, b);
}
