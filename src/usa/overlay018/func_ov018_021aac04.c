/* Ov018_AddWhirlSprites: draw the gauge cell run at cursor *a1 and return the
 * drawn count (advancing the cursor by 8*count). Primes the palette via
 * NNS_G2dTickCellAnimation, then renders through NNS_G2dMakeCellToOams with the position fixed at
 * ((a2+0x80)<<12, 0x60000) and the shared attribute word at data_ad860+0x8f8.
 */

extern int NNS_G2dGetOamManagerOamCapacity(int glyph);
extern void NNS_G2dTickCellAnimation(void *pal, int len);
extern int NNS_G2dMakeCellToOams(int handle, int code, int pal, int z, int *pos, int x, int y);
extern char data_ov018_021ae04c[];
extern char gOv018_Allocator[];

int Ov018_AddWhirlSprites(int a0, int *a1, int a2) {
    int pos[2];
    int r = NNS_G2dGetOamManagerOamCapacity(a0);
    int ret;
    NNS_G2dTickCellAnimation(data_ov018_021ae04c, 0x1000);
    pos[0] = (a2 + 0x80) << 12;
    pos[1] = 0x60000;
    ret = NNS_G2dMakeCellToOams(*a1, (unsigned short)r, *(int *)(gOv018_Allocator + 0x8f8), 0, pos, 0, 0);
    *a1 += ret << 3;
    return ret;
}
