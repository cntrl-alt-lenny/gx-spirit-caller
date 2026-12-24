#include "../game/ov006_core.h"

/* Puts the cursor on an item. Returns 0 when the menu does not have it. */
int Ov006_SelectPopupItem(Popup *popup, int item) {
    int column;
    int row;

    for (row = 0; row < popup->rows; row++) {
        for (column = 0; column < popup->columns; column++) {
            if (Ov006_GetPopupItem(popup, column, row) == item) {
                popup->column = column;
                popup->row = row;
                return 1;
            }
        }
    }
    return 0;
}
