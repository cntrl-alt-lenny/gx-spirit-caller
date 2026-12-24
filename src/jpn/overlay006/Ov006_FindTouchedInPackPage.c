#include "../game/ov006_tables.h"

/* What is at a point of the screen: a button or a row. Returns 0 for nothing. */
int Ov006_FindTouchedInPackPage(PackPage *page, int x, int y, Touched *touched) {
    int i;
    TouchArea *area;
    int top;
    int bottom;
    ListPlace *place;
    int j;

    touched->kind = TOUCH_NONE;
    touched->a = 0;
    touched->b = 0;
    area = gOv006_PackPageTouchAreas;
    for (i = 0; i < 3; i++, area++) {
        if (Ov006_HasMorePackText(&gOv006_PackInfo) == 0) {
            if (area->button == PACK_BUTTON_MORE_TEXT) {
                continue;
            }
        }
        if (x >= area->area.left && y >= area->area.top && x <= area->area.right
            && y <= area->area.bottom) {
            touched->kind = TOUCH_BUTTON;
            touched->a = area->button;
            return 1;
        }
    }
    place = &page->places[page->place];
    for (j = 0, top = 33, bottom = 49; j < PACK_ROWS;
        j++, top += PACK_ROW_HEIGHT, bottom += PACK_ROW_HEIGHT) {
        /* volatile: the original reads it for each row */
        int row = *(volatile int *)&place->first + j;

        if (row < 0) {
            continue;
        }
        if (row >= place->count) {
            continue;
        }
        if (x >= 12 && y >= top && x < 222 && y < bottom) {
            touched->kind = TOUCH_ROW;
            touched->a = j;
            return 1;
        }
    }
    touched->kind = TOUCH_NONE;
    return 0;
}
