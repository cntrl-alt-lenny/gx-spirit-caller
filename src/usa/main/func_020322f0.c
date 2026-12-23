/* func_020322f0: 2-u32 setter at offsets 0x10 and 0x14 (same shape
 * as func_02031f9c; different enclosing struct).
 *
 *     str r1, [r0, #0x10]
 *     str r2, [r0, #0x14]
 *     bx  lr
 */

void func_020322f0(void *obj, int a, int b) {
    *(int *)((char *)obj + 0x10) = a;
    *(int *)((char *)obj + 0x14) = b;
}
