extern void Text_SkipGlyph(int *, int, int, int, int, int);
extern void Text_Layout(int a, int b, int c, int d, int e, int f, void *fn);

void Text_Measure(int a, int b, int c, int d, int e) {
    Text_Layout(a, b, 0, c, d, e, Text_SkipGlyph);
}
