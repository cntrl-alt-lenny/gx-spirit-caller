#include "../game/buddy_service.h"

/* 1: no data is attached (buddy, info, signatures), so the profile can be removed. */
int Gpi_IsProfileUnused(GpProfile *profile) {
    if (profile != 0 && profile->info == 0 && profile->buddy == 0 && profile->peerSignature == 0 &&
        profile->authSignature == 0) {
        return 1;
    }
    return 0;
}
