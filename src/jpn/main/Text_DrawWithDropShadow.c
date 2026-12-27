#include "../game/text.h"

/* Draws the shadow. */
extern void Text_DrawShadowGlyph(TextState *text, int code, char *tiles, int x, int y, int size);

void Text_DrawWithDropShadow(TextState *text, char *string, char *tiles, int x, int y, int size) {
    Text_SetPadding(text, 0, 0);
    Text_Layout(text, string, tiles, x + 1, y + 1, size, Text_DrawShadowGlyph);
    Text_SetPadding(text, 1, 1);
    Text_Layout(text, string, tiles, x, y, size, Text_DrawGlyph);
}
