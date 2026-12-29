#include "../game/text.h"

void Text_DrawOwn(TextState *text, char *string, char *tiles, int x, int y, int size) {
    gTextSettings.drawingShadow = 0;
    gTextSettings.colour = text->colour;
    text->fixed = 1;
    Text_Layout(text, string, tiles, x, y, size, Text_DrawOwnGlyph);
}
