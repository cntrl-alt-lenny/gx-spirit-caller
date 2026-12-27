#include "../game/text.h"

void Text_SetPadding(TextState *text, u32 right, u32 bottom) {
    text->marginRight = right;
    text->marginBottom = bottom;
}
