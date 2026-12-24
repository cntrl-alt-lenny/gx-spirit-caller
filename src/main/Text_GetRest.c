/* Text_GetRest: u32 getter at offset 0x28.
 *
 *     ldr r0, [r0, #0x28]
 *     bx  lr
 */

int Text_GetRest(void *p) {
    return *(int *)((char *)p + 0x28);
}
