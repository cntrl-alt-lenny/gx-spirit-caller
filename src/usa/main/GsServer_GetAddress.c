/* GsServer_GetAddress: u32 getter at offset 0x0.
 *
 *     ldr r0, [r0, #0x0]
 *     bx  lr
 */

int GsServer_GetAddress(void *p) {
    return *(int *)p;
}
