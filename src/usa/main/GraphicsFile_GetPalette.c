/* GraphicsFile_GetPalette: twin of GraphicsFile_GetMap with 'PALT' (0x50414c54)
 * magic and +0xc offset. Style B.
 */

extern int GraphicsFile_FindBlock(int arg, int sig);

int GraphicsFile_GetPalette(int arg) {
    return GraphicsFile_FindBlock(arg, 0x50414c54) + 0xc;
}
