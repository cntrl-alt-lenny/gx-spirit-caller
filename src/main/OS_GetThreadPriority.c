/* OS_GetThreadPriority: u32 getter at offset 0x70.
 *
 *     ldr r0, [r0, #0x70]
 *     bx  lr
 */

int OS_GetThreadPriority(void *p) {
    return *(int *)((char *)p + 0x70);
}
