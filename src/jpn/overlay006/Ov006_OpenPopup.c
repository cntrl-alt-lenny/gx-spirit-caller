#include "../game/ov006_core.h"

extern const u32 data_020fe050[];               /* the script of the window */

/* Opens a menu with the anchor of its table at a point; item is the one with the cursor, or -1. The
 * two menus of related cards cannot move a card from where there is none. */
int Ov006_OpenPopup(Popup *popup, int number, int item, int x, int y) {
    PopupMenu *menu;
    CardStore *store;

    if (gSave.language == LANGUAGE_JAPANESE) {
        menu = &gOv006_PopupsJapanese[number];
    } else {
        menu = &gOv006_Popups[number];
    }
    popup->menu = number;
    store = &gOv006_CardStore;
    popup->columns = menu->columns;
    popup->rows = menu->rows;
    popup->column = menu->column;
    popup->row = menu->row;
    switch (popup->menu) {
    case MENU_MOVE:
    case MENU_TRUNK_CARD:
    case MENU_TRUNK_FUSION_CARD:
    case MENU_MISSING_CARD:
    case MENU_DECK_CARD:
    case MENU_SIDE_CARD:
    case MENU_FUSION_CARD:
        if (popup->withMark != 0) {
            popup->columns += popup->hasRelated != 0 ? 2 : 1;
        }
        break;
    }
    if (item >= 0) {
        Ov006_SelectPopupItem(popup, item);
    }
    /* The texts are in tiles, the items are not. */
    popup->textX = menu->helpPlace == HELP_RIGHT && popup->columns % 2 != 0 ? -4 : 0;
    popup->textY = menu->helpPlace == HELP_ABOVE ? -21
        : menu->helpPlace == HELP_BELOW && popup->rows % 2 != 0 ? -4 : 0;
    popup->oldColumn = popup->column;
    popup->oldRow = popup->row;
    popup->redrawHelp = 1;
    popup->touched.kind = TOUCH_NONE;
    popup->touched.a = 0;
    popup->touched.b = 0;
    Fill32(0, popup->disabled, sizeof(popup->disabled));
    switch (popup->menu) {
    case MENU_RELATED_CARD:
        if (Ov006_GetCardAmount(store, LIST_TRUNK, popup->card) == 0) {
            popup->disabled[0] |= 0x7;
        }
        if (Ov006_GetCardAmount(store, LIST_DECK, popup->card) == 0) {
            popup->disabled[0] |= 0x38;
        }
        if (Ov006_GetCardAmount(store, LIST_SIDE, popup->card) == 0) {
            popup->disabled[0] |= 0x1c0;
        }
        if (Ov006_GetCardAmount(store, LIST_TRUNK, popup->card) > 0) {
            popup->column = 1;
            popup->row = 0;
        } else if (Ov006_GetCardAmount(store, LIST_DECK, popup->card) > 0) {
            popup->column = 0;
            popup->row = 1;
        } else if (Ov006_GetCardAmount(store, LIST_SIDE, popup->card) > 0) {
            popup->column = 1;
            popup->row = 2;
        }
        break;
    case MENU_RELATED_FUSION_CARD:
        if (Ov006_GetCardAmount(store, LIST_TRUNK, popup->card) == 0) {
            popup->disabled[0] |= 0x3;
        }
        if (Ov006_GetCardAmount(store, LIST_FUSION, popup->card) == 0) {
            popup->disabled[0] |= 0xc;
        }
        if (Ov006_GetCardAmount(store, LIST_TRUNK, popup->card) > 0) {
            popup->column = 1;
            popup->row = 0;
        } else if (Ov006_GetCardAmount(store, LIST_FUSION, popup->card) > 0) {
            popup->column = 0;
            popup->row = 1;
        }
        break;
    }
    Ov006_PlacePopup(popup, x, y);
    Ov006_InitPopupWindow(popup);
    if (menu->texts != 0 || IS_JUMP_MENU(popup->menu)) {
        Ov006_DrawPopupSections(popup);
    }
    Ov006_LoadPopupWindow(popup);
    Ov006_DrawPopupWindow(popup);
    Ov006_ShowPopupWindow(popup, 1);
    if (menu->texts != 0 || IS_JUMP_MENU(popup->menu)) {
        Ov006_ShowPopupText(popup, 1);
    }
    popup->script = Script_Open(data_020fe050);
    Script_Start(popup->script);
    Script_SetSharedValue(5, menu->icons);
    Ov006_UpdatePopupItems(popup);
    return 1;
}
