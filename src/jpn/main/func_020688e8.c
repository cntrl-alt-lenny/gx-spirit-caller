/* func_020688e8: u32 getter at offset 0x20.
 *
 *     ldr r0, [r0, #0x20]
 *     bx  lr
 */

int func_020688e8(void *p) {
    return *(int *)((char *)p + 0x20);
}
