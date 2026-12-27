#include "../game/text.h"

/* Draw the glyph at the current cursor. */
extern void Text_DrawGlyph8bpp(TextState *text, int code, char *tiles, int x, int y, int size);

void Text_Draw8bpp(TextState *text, char *string, char *tiles, int x, int y, int size) {
    Text_Layout(text, string, tiles, x, y, size, Text_DrawGlyph8bpp);
}
