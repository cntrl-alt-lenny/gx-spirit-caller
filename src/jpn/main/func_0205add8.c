/* func_0205add8: family 14b92c28 — try Gpi_AppendString(a, *a+0x450, b);
 * return its result if non-zero, else return the same call with c.
 *
 *     push  {r4, r5, r6, lr}
 *     mov   r6, r0
 *     ldr   r4, [r6, #0x0]
 *     mov   r5, r2               ; c
 *     mov   r2, r1               ; b
 *     add   r1, r4, #0x450
 *     bl    Gpi_AppendString
 *     cmp   r0, #0x0
 *     popne {r4, r5, r6, pc}     ; if (r != 0) return r
 *     mov   r0, r6
 *     mov   r2, r5
 *     add   r1, r4, #0x450
 *     bl    Gpi_AppendString
 *     cmp   r0, #0x0
 *     moveq r0, #0x0
 *     pop   {r4, r5, r6, pc}
 */

extern int Gpi_AppendString(void *context, void *buffer, char *text);

int func_0205add8(void *a, char *b, char *c) {
    char *base = *(char **)a;        /* kept in a callee-saved reg across both calls */
    int r = Gpi_AppendString(a, base + 0x450, b);
    if (r != 0) return r;
    r = Gpi_AppendString(a, base + 0x450, c);
    if (r != 0) return r;
    return 0;
}
