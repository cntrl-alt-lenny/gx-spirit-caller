/* Bit 7 in gG3dGlobal marks the calculation as done. Return the separate data_021a1938. */

#include <nitro/types.h>

typedef struct {
    u8 _pad[0xfc];
    u32 f_fc;
} state_021a18b8_t;

extern state_021a18b8_t gG3dGlobal;
extern state_021a18b8_t data_021a1938;
extern void calcSrtCameraMtx_(void);

state_021a18b8_t *func_02081fd0(void) {
    if (!(gG3dGlobal.f_fc & 0x80)) {
        calcSrtCameraMtx_();
        gG3dGlobal.f_fc |= 0x80;
    }
    return &data_021a1938;
}
