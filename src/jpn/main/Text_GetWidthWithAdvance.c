#include "../game/text.h"

int Text_GetWidthWithAdvance(char *string, int size, int advance) {
    TextState text;

    Text_InitArea(&text, 32, 2);
    Text_SetSpacing(&text, advance, 0);
    Text_Layout(&text, string, 0, 0, 0, size, (DrawGlyph)Text_SkipGlyph);
    return text.x;
}
