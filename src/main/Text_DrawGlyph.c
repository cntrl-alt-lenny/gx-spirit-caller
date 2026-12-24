extern int gTextSettings;
extern void func_020037d0(int *, int, int, int, int, int);
extern void func_02003a4c(int *, int, int, int, int, int);

void Text_DrawGlyph(int *a0, int a1, int a2, int a3, int a4, int a5) {
    if (gTextSettings != 0) {
        func_020037d0(a0, a1, a2, a3, a4, a5);
        return;
    }
    func_02003a4c(a0, a1, a2, a3, a4, a5);
}
