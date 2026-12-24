#include "../game/ov000_core.h"

void Ov000_InitButton(Ov000Button *button, u32 x, u32 y, u32 width, u32 height) {
    Fill32(0, button, sizeof(*button));

    u8 width8 = width, height8 = height;

    button->x = x;
    button->y = y;
    button->width = width8;
    button->height = height8;
    button->active = 1;
    button->shown = 1;
}
