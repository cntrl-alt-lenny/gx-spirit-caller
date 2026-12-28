/* The inverse of the camera and scale matrix. It is worked out on first use; bit 7 of the word at 0xfc of
 * gG3dGlobal says that it is up to date. */

#include <nitro/types.h>

typedef struct {
    u8 _pad[0xfc];
    u32 f_fc;
} state_021a18b8_t;

extern state_021a18b8_t gG3dGlobal;
extern state_021a18b8_t gNNS_G3dGlb_InvSrtCameraMtx;
extern void calcSrtCameraMtx_(void);

state_021a18b8_t *G3d_GetInverseModelViewMatrix(void) {
    if (!(gG3dGlobal.f_fc & 0x80)) {
        calcSrtCameraMtx_();
        gG3dGlobal.f_fc |= 0x80;
    }
    return &gNNS_G3dGlb_InvSrtCameraMtx;
}
