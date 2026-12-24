#include "../game/ov000_core.h"

void Ov000_InitScrollBar(Ov000Curve *bar, int x, int y, int width, int height, int arrowHeight,
    int thumbHeight, int total, int page) {
    Fill32(0, bar, sizeof(*bar));
    bar->x = x;
    bar->y = y;
    bar->width = (u8)width;
    bar->height = (u8)height;
    bar->arrowHeight = (u8)arrowHeight;
    bar->thumbHeight = (u8)thumbHeight;
    bar->total = (u16)total;
    bar->page = (u8)page;
    bar->thumbY = y + arrowHeight;
    bar->active = 1;
    bar->shown = 1;
}
