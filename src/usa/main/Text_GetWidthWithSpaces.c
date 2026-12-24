typedef struct {
    int f0;
    int f4;
    int f8;
    char pad[0x28];
} Buf_02005554;

extern void Text_InitArea(Buf_02005554 *b, int size, int n);
extern void Text_SetSpaceWidth(Buf_02005554 *b, int a);
extern void Text_SkipGlyph(int *, int, int, int, int, int);
extern void Text_Layout(Buf_02005554 *b, int a1, int a2, int a3, int a4, int a5, void *fn);

int Text_GetWidthWithSpaces(char *a0, int a1, int a2) {
    Buf_02005554 buf;

    Text_InitArea(&buf, 0x20, 2);
    Text_SetSpaceWidth(&buf, a2);
    Text_Layout(&buf, (int)a0, 0, 0, 0, a1, Text_SkipGlyph);
    return buf.f8;
}
