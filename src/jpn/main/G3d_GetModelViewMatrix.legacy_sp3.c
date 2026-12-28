#include "../game/model_matrices.h"

/* G3d_GetModelViewMatrix: shape-clone of G3d_GetInverseModelViewMatrix — same lazy-init pattern
 * on gG3dGlobal.f_fc, but returns a different state object
 * (&gG3dGlobal_SrtCameraMtx instead of &gNNS_G3dGlb_InvSrtCameraMtx).
 */

#include <nitro/types.h>

typedef struct {
    u8 _pad[0xfc];
    u32 f_fc;
} state_021a18b8_t;

extern state_021a18b8_t gG3dGlobal;
struct Mtx43;
extern void calcSrtCameraMtx_(void);

struct Mtx43 *G3d_GetModelViewMatrix(void) {
    if (!(gG3dGlobal.f_fc & 0x80)) {
        calcSrtCameraMtx_();
        gG3dGlobal.f_fc |= 0x80;
    }
    return (struct Mtx43 *)&gG3dGlobal_SrtCameraMtx;
}
