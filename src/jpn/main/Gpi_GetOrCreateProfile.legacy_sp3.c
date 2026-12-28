#include "../game/buddy_service.h"

extern char gGpiProfileIdAssertText[];
extern char gGpiProfileFileName[];

/* Returns the stored GpProfile, adding one first if there is none. An id of 0 or less fails an
 * assertion. */
void *Gpi_GetOrCreateProfile(GpConnection **connection, int profileId) {
    GpProfileList *list = &(*connection)->profileList;
    GpProfile *found;

    if (profileId <= 0) {
        Assert_Fail(gGpiProfileIdAssertText, gGpiProfileFileName, 0, 0x2b5);
    }
    if (profileId <= 0) {
        return 0;
    }
    if (Gpi_FindProfile(connection, profileId, &found) != 0) {
        return found;
    }
    {
        GpProfile profile = {0};

        profile.profileId = profileId;
        profile.userId = 0;
        profile.info = 0;
        profile.authSignature = 0;
        profile.peerSignature = 0;
        profile.requestCount = 0;
        GsHash_SetItem(list->table, &profile);
    }
    list->count++;
    if (Gpi_FindProfile(connection, profileId, &found) != 0) {
        return found;
    }
    return 0;
}
