#include "../game/text.h"

void Text_SetSpacing(TextState *text, int advance, int lineHeight) {
    text->advance = advance & 0xff;
    text->lineHeight = lineHeight & 0xff;
}
