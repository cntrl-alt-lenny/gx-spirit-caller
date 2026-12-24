typedef void (*DrawGlyph)(int *, int, int, int, int, int);
extern void Text_SetPadding(void *a, unsigned int b, unsigned int c);
extern void func_02003c68(int *, int, int, int, int, int);
extern void Text_DrawGlyph(int *, int, int, int, int, int);
extern void Text_Layout(void *, int, int, int, int, int, DrawGlyph);

void Text_DrawWithOutline(void *a0, char *a1, int a2, int a3, int a4, int a5) {
    Text_SetPadding(a0, 2, 2);
    Text_Layout(a0, (int)a1, a2, a3 - 1, a4 - 1, a5, func_02003c68);
    Text_SetPadding(a0, 2, 1);
    Text_Layout(a0, (int)a1, a2, a3 - 1, a4, a5, func_02003c68);
    Text_SetPadding(a0, 2, 0);
    Text_Layout(a0, (int)a1, a2, a3 - 1, a4 + 1, a5, func_02003c68);
    Text_SetPadding(a0, 1, 1);
    Text_Layout(a0, (int)a1, a2, a3, a4, a5, Text_DrawGlyph);
}
