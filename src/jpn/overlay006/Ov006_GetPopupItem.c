#include "../game/ov006_core.h"

/* The item at a place: ITEM_..., or an icon; -1 for none. The menus about a card can have one or
 * two more than their table: the related cards, and the mark. */
int Ov006_GetPopupItem(Popup *popup, int column, int row) {
    PopupMenu *menu;
    short *items;
    int index;

    if (gSave.language == LANGUAGE_JAPANESE) {
        menu = &gOv006_PopupsJapanese[popup->menu];
    } else {
        menu = &gOv006_Popups[popup->menu];
    }
    items = menu->items;
    if (items == 0) {
        return -1;
    }
    index = popup->columns * row + column;
    if (index >= menu->columns * menu->rows) {
        if (popup->hasRelated != 0) {
            if (index == menu->columns * menu->rows) {
                return ITEM_RELATED;
            }
            return popup->mark != 0 ? ITEM_MARK_OFF : ITEM_MARK_ON;
        } else {
            return popup->mark != 0 ? ITEM_MARK_OFF : ITEM_MARK_ON;
        }
    }
    return items[index];
}
