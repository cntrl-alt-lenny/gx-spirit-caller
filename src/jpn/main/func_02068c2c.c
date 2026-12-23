/* func_02068c2c: u32 getter at offset 0x4ec.
 *
 *     ldr r0, [r0, #0x4ec]
 *     bx  lr
 */

int func_02068c2c(void *p) {
    return *(int *)((char *)p + 0x4ec);
}
