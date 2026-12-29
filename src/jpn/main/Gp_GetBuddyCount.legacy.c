#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

/* Writes the number of buddies. */
int Gp_GetBuddyCount(GpConnection **connection, int *count) {
    GpConnection *c;

    if (connection == 0 || (c = *connection) == 0) {
        return GP_INVALID_CALL;
    }
    if (c->isIdle != 0) {
        *count = 0;
        return GP_NO_ERROR;
    } else {
        *count = c->profileList.numBuddies;
        return GP_NO_ERROR;
    }
}
