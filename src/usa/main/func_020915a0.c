/* func_020915a0: u32 setter at offset 0xb4.
 *
 *     str r1, [r0, #0xb4]
 *     bx  lr
 */

void func_020915a0(void *p, int value) {
    *(int *)((char *)p + 0xb4) = value;
}
