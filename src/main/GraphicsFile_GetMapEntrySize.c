/* GraphicsFile_GetMapEntrySize: lookup-or-zero. Calls GraphicsFile_FindBlock(x, 'BGDT')
 * and returns r->byte_a if non-null, else 0. Predicated
 * `ldrneb` + `moveq`.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r1, .L_0201d6d0                ; 'BGDT'
 *     bl    GraphicsFile_FindBlock
 *     cmp   r0, #0x0
 *     ldrneb r0, [r0, #0xa]
 *     moveq r0, #0x0
 *     ldmia sp!, {r3, pc}
 *  .L_0201d6d0: .word 0x42474454
 */

extern unsigned char *GraphicsFile_FindBlock(int x, int sig);

int GraphicsFile_GetMapEntrySize(int x) {
    unsigned char *r = GraphicsFile_FindBlock(x, 0x42474454);
    if (r != 0) return r[0xa];
    return 0;
}
