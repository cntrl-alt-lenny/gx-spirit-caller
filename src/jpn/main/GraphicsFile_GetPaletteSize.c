/* GraphicsFile_GetPaletteSize: helper-call + null-check + shift. Ternary form drives
 * mwcc to emit the predicated body BEFORE the moveq fallback (matching
 * orig's `ldrne; movne; moveq; bx lr` order).
 */

extern void *GraphicsFile_FindBlock(void *self, unsigned int tag);

int GraphicsFile_GetPaletteSize(void *self) {
    int *p = (int *)GraphicsFile_FindBlock(self, 0x50414c54u);
    return (p != 0) ? (p[2] << 1) : 0;
}
