#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

/* A GpProfileVisitor. Clears buddy, both signatures and requestCount of a profile. */
int Gpi_ClearProfileFields(GpConnection **connection, GpProfile *profile, void *unused) {
    profile->buddy = 0;
    profile->authSignature = 0;
    profile->requestCount = 0;
    profile->peerSignature = 0;
    return 1;
}
