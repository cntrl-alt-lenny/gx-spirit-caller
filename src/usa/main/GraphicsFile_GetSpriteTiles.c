/* GraphicsFile_GetSpriteTiles: clone of GraphicsFile_GetBackgroundTiles with different magic constant
 * (0x4f424a44 = 'DJBO'? actually 'DJBO' reversed) and base offset 0x20.
 */

extern void *GraphicsFile_FindBlock(void *self, unsigned int tag);

void *GraphicsFile_GetSpriteTiles(void *self) {
    char *p = (char *)GraphicsFile_FindBlock(self, 0x4f424a44u);
    unsigned int len = *(unsigned int *)(p + 0xc);
    return p + 0x20 + ((len + 3) & ~3u);
}
