#include "../game/text.h"

void Text_SetColours(u32 colour, u32 shadow) {
    gTextSettings.area.colour = colour;
    gTextSettings.area.shadow = shadow;
    gTextSettings.colour = colour;
    gTextSettings.shadow = shadow;
}
