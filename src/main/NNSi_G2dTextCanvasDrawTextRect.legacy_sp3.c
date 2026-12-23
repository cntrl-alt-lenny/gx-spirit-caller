struct S { int pad0; char **f4; int f8; int fc; };

extern int NNSi_G2dFontGetTextHeight(char **a, int b, const char *c);
extern void NNSi_G2dTextCanvasDrawTextAlign(struct S *a0, int a1, int a2, int a3, int a4, int flags, const char *x0);

void NNSi_G2dTextCanvasDrawTextRect(struct S *a0, int a1, int a2, int a3, int a4, int a5, int flags, const void *x0)
{
    if (flags & 0x100) {
        a2 += a4 - NNSi_G2dFontGetTextHeight(a0->f4, a0->fc, x0);
    } else if (flags & 0x80) {
        int t = NNSi_G2dFontGetTextHeight(a0->f4, a0->fc, x0);
        a2 += (a4 + 1) / 2 - (t + 1) / 2;
    }
    NNSi_G2dTextCanvasDrawTextAlign(a0, a1, a2, a3, a5, flags, x0);
}
