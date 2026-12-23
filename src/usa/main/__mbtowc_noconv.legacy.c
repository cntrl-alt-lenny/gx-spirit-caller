/* __mbtowc_noconv: 2 null guards, optional byte-out, boolean end-of-string test.
 *
 *     cmp r1, #0x0
 *     moveq r0, #0x0
 *     bxeq lr
 *     cmp r2, #0x0
 *     mvneq r0, #0x0
 *     bxeq lr
 *     cmp r0, #0x0
 *     ldrneb r2, [r1]
 *     strneh r2, [r0]
 *     ldrsb r0, [r1]
 *     cmp r0, #0x0
 *     moveq r0, #0x0
 *     movne r0, #0x1
 *     bx lr
 */

int __mbtowc_noconv(short *out, char *src, void *ctx) {
    if (src == 0) {
        return 0;
    }
    if (ctx == 0) {
        return -1;
    }
    if (out != 0) {
        *out = *(unsigned char *)src;
    }
    if (*src == 0) {
        return 0;
    }
    return 1;
}
