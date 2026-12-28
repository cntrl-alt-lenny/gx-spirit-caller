/* func_02068430: u8 setter at offset 0x14 (strb). Counterpart of
 * GsServer_GetDataFlags getter.
 *
 *     strb r1, [r0, #0x14]
 *     bx   lr
 */

void func_02068430(void *p, unsigned char value) {
    *((unsigned char *)p + 0x14) = value;
}
