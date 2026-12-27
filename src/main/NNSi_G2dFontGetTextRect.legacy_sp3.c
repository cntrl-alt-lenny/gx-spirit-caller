/* NNSi_G2dFontGetTextRect: measure a multi-line string: each NNSi_G2dFontGetStringWidth call
 * measures one line and advances str; out gets the widest line and the
 * total height ((lines - 1) * (spacing + line height) - spacing). */
typedef struct {
    signed char _pad_00;
    signed char height;
} Font;
typedef struct {
    Font *font;
    int (*next)(void *st);
} Ctx;
typedef struct {
    int w;
    int h;
} Size;
extern int NNSi_G2dFontGetStringWidth(Ctx *c, int spacing, const char *str, const char **end);

void NNSi_G2dFontGetTextRect(Size *out, Ctx *c, int a1, int spacing, const char *str) {
    Size res = {0, 0};
    int lines = 1;

    while (str != 0) {
        int w = NNSi_G2dFontGetStringWidth(c, a1, str, &str);
        if (w > res.w) {
            res.w = w;
        }
        lines++;
    }
    res.h = (lines - 1) * (spacing + c->font->height) - spacing;
    *out = res;
}
