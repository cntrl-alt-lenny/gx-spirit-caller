#include "../game/text.h"

/* Draw a glyph using the current colour. */
extern void Text_DrawGlyph8bpp(TextState *text, int code, char *tiles, int x, int y, int size);

void Text_Draw8bppWithPalette(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    gTextSettings.colour = text->colour;
    Text_Layout(text, string, tiles, x, y, size, Text_DrawGlyph8bpp);
}
