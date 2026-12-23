/* NNSi_G2dSrtcSetInitialValue: C-42 — memset-like + field writes.
 *
 *   push {r4, lr}; mov r4, r0
 *   add r1, r4, #4; mov r0, #0; mov r2, #24
 *   bl MIi_CpuClear16       ; helper(0, &self->f4, 24)
 *   mov r0, #4096; str r0, [r4, #4]; str r0, [r4, #8]
 *   pop
 */

#include <nitro/mi.h>

struct F0207f8a0 {
    char pad0[4];
    int f4;
    int f8;
};

void NNSi_G2dSrtcSetInitialValue(struct F0207f8a0 *self) {
    MIi_CpuClear16(0, &self->f4, 24);
    self->f4 = 4096;
    self->f8 = 4096;
}
