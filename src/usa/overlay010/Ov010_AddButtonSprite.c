#include "../game/ov010_core.h"

int Ov010_AddButtonSprite(TouchButton *button, Sprite **out, int *room) {
    int position[2];
    int cell;
    int count;

    position[0] = FX(button->x);
    position[1] = FX(button->y);
    cell = Ov010_IsButtonDown(button) == 1 ? 1 : 0;
    count = NNS_G2dMakeCellToOams(*out, (u16)*room, button->cells[cell], 0, position, 0, 0);
    *out += count;
    *room -= count;
    return count;
}
