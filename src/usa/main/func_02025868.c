/* func_02025868: u32 getter at offset 0xa4.
 *
 *     ldr r0, [r0, #0xa4]
 *     bx  lr
 */

int func_02025868(void *p) {
    return *(int *)((char *)p + 0xa4);
}
