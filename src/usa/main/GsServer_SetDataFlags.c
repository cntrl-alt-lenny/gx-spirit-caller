/* GsServer_SetDataFlags: u8 setter at offset 0x14 (strb). Counterpart of
 * GsServer_GetDataFlags getter.
 *
 *     strb r1, [r0, #0x14]
 *     bx   lr
 */

void GsServer_SetDataFlags(void *p, unsigned char value) {
    *((unsigned char *)p + 0x14) = value;
}
