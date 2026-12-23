/* func_02081e60: u32 setter at offset 0x2c.
 *
 *     str r1, [r0, #0x2c]
 *     bx  lr
 */

void func_02081e60(void *p, int value) {
    *(int *)((char *)p + 0x2c) = value;
}
