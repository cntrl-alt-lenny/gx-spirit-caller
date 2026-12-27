/* NNSi_G2dTextCanvasDrawTextAlign: advance an in/out cursor (x, passed by value+pointer to
 * NNSi_G2dTextCanvasDrawString) by a per-step increment, optionally biasing the position
 * argument via NNSi_G2dFontGetStringWidth depending on two flag bits (0x800 / 0x400),
 * accumulating a running total (a2) each pass. */
extern int NNSi_G2dFontGetStringWidth(char **a, int spacing, const char *str, const char **end);
extern void NNSi_G2dTextCanvasDrawString(void *cur, int a1, int a2, int a3, const char *a4,
    const char **out);
struct S020816f4 {
    int pad0;
    char **field_4;
    int field_8;
    int field_c;
};

void NNSi_G2dTextCanvasDrawTextAlign(struct S020816f4 *canvas, int left, int y, int width,
    int colour,
    int flags, const char *text) {
    char step = (*canvas->field_4)[1];
    int inc = canvas->field_c + step;
    const char *x = text;

    if (x == 0) {
        return;
    }
    do {
        int r1 = left;

        if (flags & 0x800) {
            int t = NNSi_G2dFontGetStringWidth(canvas->field_4, canvas->field_8, x, 0);

            r1 = left + (width - t);
        } else if (flags & 0x400) {
            int half = (width + 1) / 2;
            int t = NNSi_G2dFontGetStringWidth(canvas->field_4, canvas->field_8, x, 0);

            r1 = left + (half - (t + 1) / 2);
        }
        NNSi_G2dTextCanvasDrawString(canvas, r1, y, colour, x, &x);
        y += inc;
    } while (x != 0);
}
