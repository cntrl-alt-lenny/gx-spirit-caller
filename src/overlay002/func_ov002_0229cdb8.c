/* func_ov002_0229cdb8: family be365725 sibling of 0229cd88 — same
 * shape, second helper strcat.
 *
 *     push  {r4, lr}
 *     mov   r2, #0x20000
 *     rsb   r2, r2, #0x0
 *     mov   r4, r0
 *     tst   r1, r2
 *     bne   .L
 *     mov   r0, r1
 *     bl    DialogText_Get
 *     mov   r1, r0
 *  .L:
 *     mov   r0, r4
 *     bl    strcat
 *     pop   {r4, pc}
 */

#include <runtime/string.h>

extern int DialogText_Get(unsigned int v);

void func_ov002_0229cdb8(void *self, unsigned int arg1) {
    int x = arg1;
    if (!(arg1 & 0xfffe0000)) x = DialogText_Get(arg1);
    strcat(self, x);
}
