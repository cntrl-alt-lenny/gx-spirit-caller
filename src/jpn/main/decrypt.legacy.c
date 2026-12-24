/* decrypt: arg-preserving 2-call composition. Calls
 * CPSi_rc4_crypt(arg0+0x1e0, arg1) and returns arg2 unchanged.
 * Style A epilogue → .legacy.c.
 *
 *     stmdb sp!, {r4, lr}
 *     add   r0, r0, #0x1e0
 *     mov   r4, r2
 *     bl    CPSi_rc4_crypt
 *     mov   r0, r4
 *     ldmia sp!, {r4, lr}
 *     bx    lr
 */

extern void CPSi_rc4_crypt(void *p, int b, int);

int decrypt(char *p, int b, int c) {
    CPSi_rc4_crypt(p + 0x1e0, b, c);
    return c;
}
