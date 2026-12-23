extern int func_0207eb40(void *);
extern int NNS_G2dMakeCellToOams(void *, unsigned short, void *, void *, int *, unsigned short, int);

int func_ov022_021aa600(void *arg0, char **arg1, void *arg2, int x, int y, int arg5) {
    int pos[2];
    int count = func_0207eb40(arg0);
    int result;
    pos[0] = x << 12;
    pos[1] = y << 12;
    result = NNS_G2dMakeCellToOams(*arg1, (unsigned short)count, arg2, 0, pos, (unsigned short)arg5, 1);
    *arg1 += result * 8;
    return result;
}
