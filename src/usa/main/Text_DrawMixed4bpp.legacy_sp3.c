#include "../game/text.h"

void Text_DrawMixed4bpp(TextState *text, char *string, char *tiles, int x, int y, int size) {
    Text_LayoutMixedWidth(text, string, tiles, x, y, size, Text_DrawMixedGlyph4bpp);
}
