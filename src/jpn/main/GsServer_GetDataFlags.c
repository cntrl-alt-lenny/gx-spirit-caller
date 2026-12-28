/* GsServer_GetDataFlags: u8 getter at offset 0x14 (ldrb — zero-extended).
 *
 *     ldrb r0, [r0, #0x14]
 *     bx   lr
 */

unsigned char GsServer_GetDataFlags(void *p) {
    return *((unsigned char *)p + 0x14);
}
