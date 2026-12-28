#include "../game/text.h"

int Text_GetWidth(const char *string, int size) {
    TextState text;

    Text_InitArea(&text, 128, 2);
    Text_Layout(&text, string, 0, 0, 0, size, (DrawGlyph)Text_SkipGlyph);
    return text.x;
}
