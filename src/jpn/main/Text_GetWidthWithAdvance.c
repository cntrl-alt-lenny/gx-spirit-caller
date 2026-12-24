typedef struct {
    int f0;
    int f4;
    int f8;
    char pad[0x28];
} Buf_020054f0;

extern void Text_InitArea(Buf_020054f0 *b, int size, int n);
extern void Text_SetSpacing(Buf_020054f0 *b, int a, int c);
extern void Text_SkipGlyph(int *, int, int, int, int, int);
extern void Text_Layout(Buf_020054f0 *b, int a1, int a2, int a3, int a4, int a5, void *fn);

int Text_GetWidthWithAdvance(int a0, int a1, int a2) {
    Buf_020054f0 buf;

    Text_InitArea(&buf, 0x20, 2);
    Text_SetSpacing(&buf, a2, 0);
    Text_Layout(&buf, a0, 0, 0, 0, a1, Text_SkipGlyph);
    return buf.f8;
}
