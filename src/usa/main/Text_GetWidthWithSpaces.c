#include "../game/text.h"

int Text_GetWidthWithSpaces(char *string, int size, int spaceWidth) {
    TextState text;

    Text_InitArea(&text, 32, 2);
    Text_SetSpaceWidth(&text, spaceWidth);
    Text_Layout(&text, string, 0, 0, 0, size, (DrawGlyph)Text_SkipGlyph);
    return text.x;
}
