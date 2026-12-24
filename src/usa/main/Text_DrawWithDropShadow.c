extern void Text_SetPadding(void *p, int x, int y);
extern void Text_Layout(int a, int b, int c, int d, int e, int f, void *fn);
extern void func_02003af8(int *, int, int, int, int, int);
extern void Text_DrawGlyph(int *a0, int a1, int a2, int a3, int a4, int a5);

void Text_DrawWithDropShadow(void *a, char *b, int c, int d, int e, int f) {
    Text_SetPadding(a, 0, 0);
    Text_Layout((int)a, (int)b, c, d + 1, e + 1, f, func_02003af8);
    Text_SetPadding(a, 1, 1);
    Text_Layout((int)a, (int)b, c, d, e, f, Text_DrawGlyph);
}
