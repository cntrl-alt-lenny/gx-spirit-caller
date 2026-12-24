/* func_ov002_0229cd88: family be365725 — if no high bits set in arg1,
 * remap it through DialogText_Get; then strcpy(self, value).
 *
 *     push  {r4, lr}
 *     mov   r2, #0x20000
 *     rsb   r2, r2, #0x0         ; r2 = 0xfffe0000
 *     mov   r4, r0
 *     tst   r1, r2
 *     bne   .L
 *     mov   r0, r1
 *     bl    DialogText_Get
 *     mov   r1, r0
 *  .L:
 *     mov   r0, r4
 *     bl    strcpy
 *     pop   {r4, pc}
 */

#include <runtime/string.h>

extern int DialogText_Get(unsigned int v);

void func_ov002_0229cd88(void *self, unsigned int arg1) {
    int x = arg1;
    if (!(arg1 & 0xfffe0000)) x = DialogText_Get(arg1);
    strcpy(self, x);
}
