#include "../game/text.h"

/* Half-width and Japanese glyphs, respectively. */
extern void Text_DrawHalfWidthGlyph4bpp(TextState *text, int code, char *tiles, int x, int y, int size);
extern void Text_DrawMixedGlyph4bpp(TextState *text, int code, char *tiles, int x, int y, int size);

void Text_DrawGlyph(TextState *text, int code, char *tiles, int x, int y, int size) {
    if (gTextSettings.halfWidth != 0) {
        Text_DrawHalfWidthGlyph4bpp(text, code, tiles, x, y, size);
    } else {
        Text_DrawMixedGlyph4bpp(text, code, tiles, x, y, size);
    }
}
