#include "../game/text.h"

void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    Text_Layout(text, string, tiles, x, y, size, Text_DrawGlyph);
}
