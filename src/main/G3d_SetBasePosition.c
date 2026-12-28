/* G3d_SetBasePosition: clone of G3d_SetBaseScale against gG3dGlobal_BasePosition.
 *
 *     ldr   r3, .L_020822e8            ; gG3dGlobal_BasePosition
 *     ldmia r0, {r0, r1, r2}
 *     stmia r3, {r0, r1, r2}
 *     ldr   r0, .L_020822ec            ; gG3dGlobal
 *     ldr   r1, [r0, #0xfc]
 *     bic   r1, r1, #0xa4
 *     str   r1, [r0, #0xfc]
 *     bx    lr
 */

#include <nitro/vec.h>

typedef struct {
    char         _pad[0xfc];
    unsigned int f_fc;
} state_020822c8_t;

extern Vec3 gG3dGlobal_BasePosition;
extern state_020822c8_t  gG3dGlobal;

void G3d_SetBasePosition(const Vec3 *src) {
    gG3dGlobal_BasePosition = *src;
    gG3dGlobal.f_fc &= ~0xa4u;
}
