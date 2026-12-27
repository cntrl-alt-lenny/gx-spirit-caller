#include "../game/text.h"

/* The default is white text, drawn all at once. Dimensions are in tiles. */
void Text_InitArea(TextState *text, int width, int height) {
    Fill32(0, text, sizeof(*text));
    text->width = (u16)width;
    text->height = (u16)height;
    text->colour = 15;
    text->delay = TEXT_INSTANT;
}
