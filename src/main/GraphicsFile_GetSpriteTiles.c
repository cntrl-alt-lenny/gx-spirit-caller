/* GraphicsFile_GetSpriteTiles: clone of GraphicsFile_GetBackgroundTiles with different magic constant
 * (0x4f424a44 = 'DJBO'? actually 'DJBO' reversed) and base offset 0x20.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r1, .L_0201d75c           ; 0x4f424a44
 *     bl    GraphicsFile_FindBlock
 *     ldr   r1, [r0, #0xc]
 *     add   r2, r0, #0x20
 *     add   r0, r1, #0x3
 *     bic   r0, r0, #0x3
 *     add   r0, r2, r0
 *     ldmia sp!, {r3, pc}
 */

extern void *GraphicsFile_FindBlock(void *self, unsigned int tag);

void *GraphicsFile_GetSpriteTiles(void *self) {
    char *p = (char *)GraphicsFile_FindBlock(self, 0x4f424a44u);
    unsigned int len = *(unsigned int *)(p + 0xc);
    return p + 0x20 + ((len + 3) & ~3u);
}
