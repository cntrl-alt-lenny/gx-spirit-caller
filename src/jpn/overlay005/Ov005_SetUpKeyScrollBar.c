#include "../game/ov005_local.h"

int Ov005_SetUpKeyScrollBar(Keyboard *keyboard) {
    ScrollBar *bar = &gOv005_ScrollBar;
    ScrollBarAreas areas = gOv005_KeyScrollBarAreas;
    int i;

    if (keyboard->rows > KEY_ROWS) {
        Ov005_ClearGlobalScrollBar(bar);
        bar->horizontal = 0;
        for (i = 0; i < SCROLL_AREAS; i++) {
            bar->areas[i].left = areas.areas[i].left;
            bar->areas[i].top = areas.areas[i].top;
            bar->areas[i].right = areas.areas[i].right;
            bar->areas[i].bottom = areas.areas[i].bottom;
        }
        bar->value = keyboard->scroll;
        bar->max = keyboard->rows - KEY_ROWS;
        bar->page = KEY_ROWS;
        bar->offset = 0;
        keyboard->thumbY = Ov005_GetScrollThumbPosition(bar);
    }
    return 1;
}
