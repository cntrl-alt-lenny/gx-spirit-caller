#include "../game/ov006_core.h"

/* The item at a point of the screen. */
void Ov006_FindTouchedPopupItem(Popup *popup, int x, int y, Touched *touched) {
    int column;
    int row;

    for (row = 0; row < popup->rows; row++) {
        int top = popup->y + row * ITEM_SIZE;

        if (y >= top && y <= top + ITEM_SIZE - 1) {
            for (column = 0; column < popup->columns; column++) {
                int left = popup->x + column * ITEM_SIZE;

                if (x >= left && x <= left + ITEM_SIZE - 1) {
                    touched->kind = TOUCH_ITEM;
                    touched->a = column;
                    touched->b = row;
                    return;
                }
            }
        }
    }
    touched->kind = TOUCH_NONE;
}
