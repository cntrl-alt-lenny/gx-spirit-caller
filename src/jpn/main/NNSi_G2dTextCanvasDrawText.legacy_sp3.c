struct S { int pad0; int f4; int f8; int fc; };
struct Size { int w; int h; };

extern void NNSi_G2dFontGetTextRect(struct Size *out, int a, int b, int c, const char *d);
extern void NNSi_G2dTextCanvasDrawTextAlign(struct S *a0, int a1, int a2, int a3, int a4, int flags, const char *x0);

void NNSi_G2dTextCanvasDrawText(struct S *a0, int x, int y, int a3, int flags, const void *a5)
{
    struct Size sz;
    NNSi_G2dFontGetTextRect(&sz, a0->f4, a0->f8, a0->fc, a5);
    if (flags & 0x10) {
        x -= (sz.w + 1) / 2;
    } else if (flags & 0x20) {
        x -= sz.w;
    }
    if (flags & 2) {
        y -= (sz.h + 1) / 2;
    } else if (flags & 4) {
        y -= sz.h;
    }
    NNSi_G2dTextCanvasDrawTextAlign(a0, x, y, sz.w, a3, flags, a5);
}
