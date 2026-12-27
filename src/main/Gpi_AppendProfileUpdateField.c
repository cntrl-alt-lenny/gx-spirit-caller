/* Gpi_AppendProfileUpdateField: family 14b92c28 sibling of 0205ae4c — same shape,
 * offset 0x440.
 *
 *     push  {r4, r5, r6, lr}
 *     mov   r6, r0
 *     ldr   r4, [r6, #0x0]
 *     mov   r5, r2
 *     mov   r2, r1
 *     add   r1, r4, #0x440
 *     bl    Gpi_AppendString
 *     cmp   r0, #0x0
 *     popne {r4, r5, r6, pc}
 *     mov   r0, r6
 *     mov   r2, r5
 *     add   r1, r4, #0x440
 *     bl    Gpi_AppendString
 *     cmp   r0, #0x0
 *     moveq r0, #0x0
 *     pop   {r4, r5, r6, pc}
 */

extern int Gpi_AppendString(void *context, void *buffer, char *text);

int Gpi_AppendProfileUpdateField(void *a, char *b, char *c) {
    char *base = *(char **)a;
    int r = Gpi_AppendString(a, base + 0x440, b);
    if (r != 0) return r;
    r = Gpi_AppendString(a, base + 0x440, c);
    if (r != 0) return r;
    return 0;
}
