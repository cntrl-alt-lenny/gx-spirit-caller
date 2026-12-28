#include "../game/text.h"

/* Lay out Japanese text without splitting a two-byte character. */
extern void Text_LayoutMixedWidth(TextState *ctx, const char *text, char *tiles, int baseX, int y,
        int size,
    DrawGlyph draw);
/* Draw the glyph at the current cursor. */
extern void Text_DrawMixedGlyph8bpp(TextState *text, int code, char *tiles, int x, int y, int size);

void Text_DrawMixed8bppWithPalette(TextState *text, char *string, char *tiles, int x, int y, int size) {
    gTextSettings.colour = text->colour;
    Text_LayoutMixedWidth(text, string, tiles, x, y, size, Text_DrawMixedGlyph8bpp);
}
