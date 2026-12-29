#include "../game/text.h"

void Text_DrawMixed8bppWithPalette(TextState *text, char *string, char *tiles, int x, int y, int size) {
    gTextSettings.colour = text->colour;
    Text_LayoutMixedWidth(text, string, tiles, x, y, size, Text_DrawMixedGlyph8bpp);
}
