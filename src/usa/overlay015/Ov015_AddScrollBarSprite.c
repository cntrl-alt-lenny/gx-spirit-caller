#include "../game/ov015_core.h"

/* Adds an arrow or the thumb. The cell is the plain one; the next one is for a touched part. */
int Ov015_AddScrollBarSprite(RangeScrollBar *bar, int area, int cell, Sprite **out, int *room) {
    int position[2];
    int count;

    if (area < SCROLL_AREAS) {
        position[0] = FX(bar->base.areas[area].left);
        position[1] = FX(bar->base.areas[area].top);
    } else {
        position[0] = FX(bar->base.areas[SCROLL_AREA_TRACK].left);
        position[1] = FX(bar->base.areas[SCROLL_AREA_TRACK].top + bar->base.value);
    }
    if (bar->touched[area] == 1) {
        cell++;
    }
    count = NNS_G2dMakeCellToOams(*out, (u16)*room, bar->cells[cell], 0, position, 0, 0);
    *out += count;
    *room -= count;
    return count;
}
