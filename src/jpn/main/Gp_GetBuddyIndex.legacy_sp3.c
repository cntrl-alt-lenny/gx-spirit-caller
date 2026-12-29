#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

/* Writes the index for Gp_GetBuddyStatus, or -1 if the profile is not a buddy. An idle connection
 * gets 0. */
int Gp_GetBuddyIndex(GpConnection **connection, int profileId, int *index) {
    GpProfile *profile;

    if (connection == 0 || *connection == 0) {
        return GP_INVALID_CALL;
    }
    if ((*connection)->isIdle != 0) {
        *index = 0;
        return GP_NO_ERROR;
    }
    if (Gpi_FindProfile(connection, profileId, &profile) != 0 && profile->buddy != 0) {
        *index = profile->buddy->index;
    } else {
        *index = -1;
    }
    return GP_NO_ERROR;
}
