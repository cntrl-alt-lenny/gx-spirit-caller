#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

/* A GpProfileVisitor. Frees what a profile holds for this login; returns 0 if it removed the
 * profile. */
int Gpi_ReleaseProfileData(GpConnection **connection, GpProfile *profile, void *unused) {
    GpConnection *c = *connection;

    if (profile->buddy != 0 && c->keepBuddies == 0) {
        GsMem_Free(profile->buddy->statusString);
        profile->buddy->statusString = 0;
        GsMem_Free(profile->buddy->locationString);
        profile->buddy->locationString = 0;
        GsMem_Free(profile->buddy);
        profile->buddy = 0;
    }
    GsMem_Free(profile->authSignature);
    profile->authSignature = 0;
    GsMem_Free(profile->peerSignature);
    profile->peerSignature = 0;
    profile->requestCount = 0;
    if (profile->info == 0 || (c->keepBuddies == 1 && profile->buddy == 0)) {
        Gpi_RemoveProfile(connection, profile);
        return 0;
    }
    return 1;
}
