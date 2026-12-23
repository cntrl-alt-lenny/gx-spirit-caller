/* func_020680a0: u32 setter at offset 0x28.
 *
 *     str r1, [r0, #0x28]
 *     bx  lr
 */

void func_020680a0(void *p, int value) {
    *(int *)((char *)p + 0x28) = value;
}
