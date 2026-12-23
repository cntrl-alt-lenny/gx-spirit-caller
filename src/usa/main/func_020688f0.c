/* func_020688f0: u32 setter at offset 0x20 (counterpart of func_020688e8
 * getter — same struct field).
 *
 *     str r1, [r0, #0x20]
 *     bx  lr
 */

void func_020688f0(void *p, int value) {
    *(int *)((char *)p + 0x20) = value;
}
