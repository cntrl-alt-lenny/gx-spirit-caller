/* func_02023f4c: 5-arg helper(u16, s16, 0x7fff, 0x3f, 0_on_stack) + return 1.
 *
 *     push {r3, lr}
 *     mov r1, #0; mov r2, r0; str r1, [sp]
 *     ldrh r0, [r2, #0xcc]; ldrsh r1, [r2, #0xca]
 *     ldr r2, [#0x7fff]; mov r3, #0x3f
 *     bl G3X_SetClearColor; mov r0, #1; pop
 */
#include <nitro/g3.h>

struct F02023f4c {
    char pad[0xca];
    signed short fca;
    unsigned short fcc;
};

int func_02023f4c(struct F02023f4c *self) {
    G3X_SetClearColor(self->fcc, self->fca, 0x7fff, 0x3f, 0);
    return 1;
}
