#include "../game/text.h"

/* A negative width restores the font's normal spacing. */
void Text_SetSpaceWidth(TextState *text, int width) {
    if (width < 0) {
        text->flags &= ~TEXT_SPACE_WIDTH;
        return;
    }
    text->space = width & 0xff;
    text->flags |= TEXT_SPACE_WIDTH;
}
