#include "../game/ov010_core.h"

void Ov010_SetButtonArea(TouchButton *button, u16 x, u16 y, u16 width, u16 height) {
    button->x = x;
    button->y = y;
    button->width = width;
    button->height = height;
}
