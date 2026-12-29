/* Free the profile data and clear the signature pointers. */
#include "../game/buddy_service.h"

void Gpi_FreeProfileFields(void *item) {
    GpProfile *profile = item;

    if (profile->buddy != 0) {
        GsMem_Free(profile->buddy->statusString);
        profile->buddy->statusString = 0;
        GsMem_Free(profile->buddy->locationString);
        profile->buddy->locationString = 0;
        GsMem_Free(profile->buddy);
        profile->buddy = 0;
    }
    Gpi_FreeProfileInfo(profile);
    GsMem_Free(profile->authSignature);
    profile->authSignature = 0;
    GsMem_Free(profile->peerSignature);
    profile->peerSignature = 0;
}
