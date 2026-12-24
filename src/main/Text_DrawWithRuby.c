typedef struct {
    char pad[0x24];
    unsigned int f24;
} Arg_02005240;
extern void Text_DrawWithOutline(int a0, char *a1, int a2, int a3, int a4, int a5);
extern void Text_DrawOwn(Arg_02005240 *a0, int a1, int a2, int a3, int a4, int a5);
extern void Text_SetColours(unsigned int a, unsigned int b);
extern Arg_02005240 gTextState;

void Text_DrawWithRuby(signed char *p, int a, int x, int y, int spacing) {
    while (*p) {
        if (*p == '$' && p[1] == 'R') {
            int m = 0;
            int n = 0;
            signed char *base;
            signed char *ruby;
            int rw;
            int width;
            int bw;
            p += 2;
            base = p;
            while (*p != '(') { p += 2; ++n; }
            *p++ = 0;
            ruby = p;
            while (*p != ')') { p += 2; ++m; }
            *p++ = 0;
            bw = spacing * n;
            width = bw < m * 8 ? m * 8 : bw;
            rw = m * 8;
            Text_DrawWithOutline((int)&gTextState, base, a, x + (width - bw) / 2, y + 8, spacing);
            Text_SetColours(15, 0);
            Text_DrawOwn(&gTextState, (int)ruby, a, x + (width - rw) / 2, y, 8);
            x += width;
        } else {
            signed char *base = p;
            int ch;
            while ((ch = *p) != 0 && ch != '$') {
                p += (ch < 0 ? 1 : 0) + 1;
            }
            *p = 0;
            Text_DrawWithOutline((int)&gTextState, base, a, x, y + 8, spacing);
            x = ((int *)&gTextState)[2];
            *p = ch;
        }
    }
}




