/* GsServer_SetListFlags: u8 setter at offset 0x15 (adjacent byte to the 0x14
 * slot touched by GsServer_SetDataFlags).
 *
 *     strb r1, [r0, #0x15]
 *     bx   lr
 */

void GsServer_SetListFlags(void *p, unsigned char value) {
    *((unsigned char *)p + 0x15) = value;
}
