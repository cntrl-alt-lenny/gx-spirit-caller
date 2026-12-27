#include "../game/text.h"

/* Draws in the selected colour. */
extern void Text_DrawOwnGlyph(TextState *text, int code, char *dst, int x, int y,
    int size);

void Text_DrawOwnWithDropShadow(TextState *text, char *string, char *tiles, int x, int y,
    int size) {
    /* Extract both colours from one copy of the style word to keep the load order. */
    u32 style = text->style;
    int colour = (style << 11) >> 28;

    text->style = style | 0x10000;
    style = (style << 7) >> 28;
    gTextSettings.drawingShadow = 1;
    gTextSettings.shadow = style;
    Text_SetPadding(text, 0, 0);
    Text_Layout(text, string, tiles, x + 1, y + 1, size, Text_DrawOwnGlyph);
    gTextSettings.drawingShadow = 0;
    gTextSettings.colour = colour;
    Text_SetPadding(text, 1, 1);
    Text_Layout(text, string, tiles, x, y, size, Text_DrawOwnGlyph);
}
