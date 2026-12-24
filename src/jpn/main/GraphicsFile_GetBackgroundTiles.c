/* GraphicsFile_GetBackgroundTiles: call helper with magic constant, then compute
 * `p + 0x1c + ((p->f_c + 3) & ~3)` (align next-block-start to 4).
 */

extern void *GraphicsFile_FindBlock(void *self, unsigned int tag);

void *GraphicsFile_GetBackgroundTiles(void *self) {
    char *p = (char *)GraphicsFile_FindBlock(self, 0x42474454u);
    unsigned int len = *(unsigned int *)(p + 0xc);
    return p + 0x1c + ((len + 3) & ~3u);
}
