#include "../game/text.h"

void Text_SetOwnColours(TextState *text, u32 colour, u32 shadow) {
    text->colour = colour;
    text->shadow = shadow;
    gTextSettings.colour = colour;
    gTextSettings.shadow = shadow;
}
