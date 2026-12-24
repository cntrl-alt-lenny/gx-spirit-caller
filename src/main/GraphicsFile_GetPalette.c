/* GraphicsFile_GetPalette: twin of GraphicsFile_GetMap with 'PALT' (0x50414c54)
 * magic and +0xc offset. Style B.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r1, .L_0201d774           ; 0x50414c54 = 'PALT'
 *     bl    GraphicsFile_FindBlock
 *     add   r0, r0, #0xc
 *     ldmia sp!, {r3, pc}
 *  .L_0201d774: .word 0x50414c54
 */

extern int GraphicsFile_FindBlock(int arg, int sig);

int GraphicsFile_GetPalette(int arg) {
    return GraphicsFile_FindBlock(arg, 0x50414c54) + 0xc;
}
