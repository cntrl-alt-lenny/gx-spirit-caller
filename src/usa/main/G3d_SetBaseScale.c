/* G3d_SetBaseScale: copy a 12-byte triple from arg0 to a global; clear bits
 * 0xa4 of a separate global's f_fc field. Inline ldm/stm struct copy
 * (C-2a form).
 */

#include <nitro/vec.h>

typedef struct {
    char         _pad[0xfc];
    unsigned int f_fc;
} state_020822a0_t;

extern Vec3 gG3dGlobal_BaseScale;
extern state_020822a0_t  gG3dGlobal;

void G3d_SetBaseScale(const Vec3 *src) {
    gG3dGlobal_BaseScale = *src;
    gG3dGlobal.f_fc &= ~0xa4u;
}
