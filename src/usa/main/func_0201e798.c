/* func_0201e798: u32 setter at offset 0x8 (counterpart of func_0201e790).
 *
 *     str r1, [r0, #0x8]
 *     bx  lr
 */

void func_0201e798(void *p, int value) {
    *(int *)((char *)p + 0x8) = value;
}
