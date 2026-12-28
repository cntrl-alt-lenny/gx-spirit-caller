#include "../game/buddy_service.h"

extern char gGpiDisconnectedError[];

/* Forgets one buddy request of the profile, without an answer to it. */
int Gp_DiscardBuddyRequest(GpConnection **connection, int profileId) {
    GpConnection *c;
    GpProfile *profile;

    if (connection == 0) {
        goto ret2_early;
    }
    c = *connection;
    if (c != 0) {
        goto main_path;
    }
ret2_early:
    return GP_INVALID_CALL;
main_path:
    if (c->isIdle != 0) {
        return GP_NO_ERROR;
    }
    if (c->connectState == GPI_DISCONNECTED) {
        Gpi_SetErrorString(connection, gGpiDisconnectedError);
        return GP_INVALID_CALL;
    }
    if (!Gpi_FindProfile(connection, profileId, &profile)) {
        return GP_NO_ERROR;
    }
    profile->requestCount -= 1;
    if (c->keepProfiles == 0 && profile->requestCount <= 0) {
        GsMem_Free(profile->authSignature);
        profile->authSignature = 0;
        if (Gpi_IsProfileUnused(profile) != 0) {
            Gpi_RemoveProfile(connection, profile);
        }
    }
    return GP_NO_ERROR;
}
