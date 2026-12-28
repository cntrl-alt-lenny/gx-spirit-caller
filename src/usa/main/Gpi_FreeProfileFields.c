/* Gpi_FreeProfileFields: teardown. If the profile is a buddy, free its two texts
 * (nulling each), then free the buddy record itself and null it. Then the stored info and the two
 * signatures.
 *
 *   r4=p; r0=[r4,#8]; cmp r0,#0; beq .L
 *   r0=[r0,#8]; bl free; [r4,#8]->_8 = 0
 *   r0=[[r4,#8],#0xc]; bl free; [r4,#8]->_c = 0
 *   r0=[r4,#8]; bl free; [r4,#8] = 0
 * .L: Gpi_FreeProfileInfo(r4); free([r4,#0x10]); [r4,#0x10]=0; free([r4,#0x18]); [r4,#0x18]=0
 */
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
