/* The inverse of the camera and scale matrix. It is worked out on first use; bit 7 of the word at 0xfc of
 * gG3dGlobal says that it is up to date. */

#include "../game/model_commands.h"
#include <nitro/types.h>

#include "../game/library_objects.h"

extern G3dGlobal gG3dGlobal;
struct Mtx43;
extern struct Mtx43 gNNS_G3dGlb_InvSrtCameraMtx;

struct Mtx43 *G3d_GetInverseModelViewMatrix(void) {
    if (!(gG3dGlobal.flags & 0x80)) {
        calcSrtCameraMtx_();
        gG3dGlobal.flags |= 0x80;
    }
    return &gNNS_G3dGlb_InvSrtCameraMtx;
}
