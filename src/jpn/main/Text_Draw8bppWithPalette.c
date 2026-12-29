#include "../game/text.h"

void Text_Draw8bppWithPalette(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    gTextSettings.colour = text->colour;
    Text_Layout(text, string, tiles, x, y, size, Text_DrawGlyph8bpp);
}
