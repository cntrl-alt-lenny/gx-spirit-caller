#include "../game/text.h"

/* Draws the outline. */
extern void Text_DrawOutlineGlyph(TextState *text, int code, char *tiles, int x, int y, int size);

void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size) {
    Text_SetPadding(text, 2, 2);
    Text_Layout(text, string, tiles, x - 1, y - 1, size, Text_DrawOutlineGlyph);
    Text_SetPadding(text, 2, 1);
    Text_Layout(text, string, tiles, x - 1, y, size, Text_DrawOutlineGlyph);
    Text_SetPadding(text, 2, 0);
    Text_Layout(text, string, tiles, x - 1, y + 1, size, Text_DrawOutlineGlyph);
    Text_SetPadding(text, 1, 1);
    Text_Layout(text, string, tiles, x, y, size, Text_DrawGlyph);
}
