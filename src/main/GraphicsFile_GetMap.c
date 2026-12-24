/* GraphicsFile_GetMap: tail-call wrapper into GraphicsFile_FindBlock with the
 * 'BGDT' (0x42474454) magic, returning result + 0x1c. Style B
 * with r3-spill push.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r1, .L_0201d70c           ; 0x42474454 = 'BGDT'
 *     bl    GraphicsFile_FindBlock
 *     add   r0, r0, #0x1c
 *     ldmia sp!, {r3, pc}
 *  .L_0201d70c: .word 0x42474454
 */

extern int GraphicsFile_FindBlock(int arg, int sig);

int GraphicsFile_GetMap(int arg) {
    return GraphicsFile_FindBlock(arg, 0x42474454) + 0x1c;
}
