/* func_02053654: u32 setter at offset 0x8. Sibling of func_02053640.
 *
 *     str r1, [r0, #0x8]
 *     bx  lr
 */

void func_02053654(void *p, int value) {
    *(int *)((char *)p + 0x8) = value;
}
