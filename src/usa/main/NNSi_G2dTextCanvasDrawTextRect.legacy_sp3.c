struct S {
    int pad0;
    char **f4;
    int f8;
    int fc;
};
extern int NNSi_G2dFontGetTextHeight(char **a, int spacing, const char *str);
extern void NNSi_G2dTextCanvasDrawTextAlign(struct S * canvas, int left, int a2, int width,
        int colour,
    int flags, const char *text);

void NNSi_G2dTextCanvasDrawTextRect(struct S * canvas, int x, int y, int width, int height,
    int colour,
    int flags, const void *text) {
    if (flags & 0x100) {
        y += height - NNSi_G2dFontGetTextHeight(canvas->f4, canvas->fc, text);
    } else if (flags & 0x80) {
        int t = NNSi_G2dFontGetTextHeight(canvas->f4, canvas->fc, text);

        y += (height + 1) / 2 - (t + 1) / 2;
    }
    NNSi_G2dTextCanvasDrawTextAlign(canvas, x, y, width, colour, flags, text);
}
