#include "../game/ov006_core.h"

/* Keeps the window on the screen, with room for the texts above or below, and scrolls its two
 * layers there. */
int Ov006_PlacePopup(Popup *popup, int x, int y) {
    PopupMenu *menu;
    short top;
    short bottom;
    int helpPlace;

    if (gSave.language == LANGUAGE_JAPANESE) {
        menu = &gOv006_PopupsJapanese[popup->menu];
    } else {
        menu = &gOv006_Popups[popup->menu];
    }
    x -= menu->anchorColumn * (short)ITEM_SIZE;
    y -= menu->anchorRow * (short)ITEM_SIZE;
    top = menu->helpPlace == HELP_ABOVE ? 20 : 3;
    bottom = menu->helpPlace == HELP_BELOW ? 172 : 189;
    if (x < 3) {
        x = 3;
    } else if (x > 253 - popup->columns * ITEM_SIZE) {
        x = 253 - popup->columns * ITEM_SIZE;
    }
    if (y < top) {
        y = top;
    } else if (y > bottom - popup->rows * ITEM_SIZE) {
        y = bottom - popup->rows * ITEM_SIZE;
    }
    popup->x = x;
    popup->y = y;
    popup->shiftX = 0;
    popup->shiftY = 0;
    helpPlace = menu->helpPlace;
    if (!helpPlace || helpPlace == HELP_BELOW) {
        popup->shiftX = -(popup->x + popup->textX);
    }
    REG_DB_BG1OFS = SCROLL_X(-(popup->x - 8)) | SCROLL_Y(-(popup->y - 8));
    REG_DB_BG2OFS = SCROLL_X(-(popup->shiftX + (popup->x + popup->textX)))
        | SCROLL_Y(-(popup->shiftY + (popup->y + popup->textY)));
    return 1;
}
