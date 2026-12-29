#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

extern char gGpiInvalidProfileError[];

int Gpi_AuthoriseBuddy(GpConnection **connection, int profileId) {
    GpConnection *c = *connection;
    GpProfile *profile;
    int result;

    if (Gpi_FindProfile(connection, profileId, &profile) == 0) {
        Gpi_SetErrorString(connection, gGpiInvalidProfileError);
        return GP_INVALID_CALL;
    }
    if (profile->authSignature == 0) {
        Gpi_SetErrorString(connection, gGpiInvalidProfileError);
        return GP_INVALID_CALL;
    }
    result = Gpi_AppendBuddyAuthorisation(connection, profile);
    if (result != 0) {
        return result;
    }
    profile->requestCount--;
    if (c->keepProfiles == 0 && profile->requestCount <= 0) {
        GsMem_Free(profile->authSignature);
        profile->authSignature = 0;
        if (Gpi_IsProfileUnused(profile) != 0) {
            Gpi_RemoveProfile(connection, profile);
        }
    }
    return GP_NO_ERROR;
}
