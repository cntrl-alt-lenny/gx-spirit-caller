struct S {
    int pad0;
    int f4;
    int f8;
    int fc;
};
struct Size {
    int w;
    int h;
};
extern void NNSi_G2dFontGetTextRect(struct Size *out, int a, int b, int spacing, const char *str);
extern void NNSi_G2dTextCanvasDrawTextAlign(struct S * canvas, int left, int a2, int width,
        int colour,
    int flags, const char *text);

void NNSi_G2dTextCanvasDrawText(struct S * canvas, int x, int y, int colour, int flags,
    const void *text) {
    struct Size sz;

    NNSi_G2dFontGetTextRect(&sz, canvas->f4, canvas->f8, canvas->fc, text);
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
    NNSi_G2dTextCanvasDrawTextAlign(canvas, x, y, sz.w, colour, flags, text);
}
