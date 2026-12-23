/* func_ov018_021aa9a8: draw a run of cells starting at the cursor *a1, advance
 * the cursor by 8*count, and return that count. Resolve the glyph handle via
 * func_0207eb40, pack the (a3,a4) position into a <<12 fixed-point stack block,
 * and hand off to the cell renderer NNS_G2dMakeCellToOams.
 */

extern int func_0207eb40(int glyph);
extern int NNS_G2dMakeCellToOams(int handle, int code, int pal, int z, int *pos, int x, int y);

int func_ov018_021aa9a8(int a0, int *a1, int a2, int a3, int a4) {
    int pos[2];
    int r = func_0207eb40(a0);
    int ret;
    pos[0] = a3 << 12;
    pos[1] = a4 << 12;
    ret = NNS_G2dMakeCellToOams(*a1, (unsigned short)r, a2, 0, pos, 0, 0);
    *a1 += ret << 3;
    return ret;
}
