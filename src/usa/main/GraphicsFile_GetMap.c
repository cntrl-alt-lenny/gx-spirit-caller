/* GraphicsFile_GetMap: tail-call wrapper into GraphicsFile_FindBlock with the
 * 'BGDT' (0x42474454) magic, returning result + 0x1c. Style B
 * with r3-spill push.
 */

extern int GraphicsFile_FindBlock(int arg, int sig);

int GraphicsFile_GetMap(int arg) {
    return GraphicsFile_FindBlock(arg, 0x42474454) + 0x1c;
}
