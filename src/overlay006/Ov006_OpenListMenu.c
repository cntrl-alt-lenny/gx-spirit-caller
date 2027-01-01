#include "game/ov006_tables.h"

/* Opens the menu of the button at the cursor, or what can be done with the card there. Returns 0
 * when there is none. */
int Ov006_OpenListMenu(ListPage *page) {
    ListView *view = &page->views[page->list];
    ButtonPlace *chosen;
    PopupPlace *places;
    PopupPlace *place;
    int count;
    int i;
    int x;
    int y;
    int menu;
    int amount;
    int frame;
    u16 card;
    u8 aboutCard;
    int mark;
    u8 withMark;
    u8 hasRelated;
    Popup *popup = &gOv006_Popup;
    CardStore *store = &gOv006_CardStore;

    switch (page->mode) {
    case PAGE_DECK_EDIT:
    case PAGE_DECK_TUNE:
        chosen = &gOv006_MenuItemsDeckEdit[page->buttonPlace];
        places = gOv006_PopupPlacesDeckEdit;
        count = MENU_PLACES;
        break;
    case PAGE_TRADE_LIST:
        chosen = &gOv006_MenuItemsTradeList[page->buttonPlace];
        places = gOv006_PopupPlacesTradeList;
        count = MENU_PLACES;
        break;
    default:
        chosen = &gOv006_MenuItemsOther[page->buttonPlace];
        places = gOv006_PopupPlacesOther;
        count = MENU_PLACES_OTHER;
        break;
    }
    if (page->cursorOnList == 0) {
        int j;
        int found;

        found = 0;
        for (j = 0; j < count; j++) {
            place = &places[j];
            if (place->button == chosen->button) {
                found = 1;
                break;
            }
        }
        if (chosen->button == BUTTON_JUMP) {
            switch (Ov006_GetSortOrder(store, page->list)) {
            case SORT_NAME:
                menu = MENU_JUMP_LETTER;
                break;
            case SORT_FRAME:
                menu = MENU_JUMP_FRAME;
                break;
            case SORT_ATTACK:
            case SORT_DEFENCE:
                menu = MENU_JUMP_POINTS;
                break;
            case SORT_LEVEL:
                menu = MENU_JUMP_LEVEL;
                break;
            case SORT_ATTRIBUTE:
                menu = MENU_JUMP_ATTRIBUTE;
                break;
            case SORT_TYPE:
                menu = MENU_JUMP_TYPE;
                break;
            case SORT_ICON:
                menu = MENU_JUMP_ICON;
                break;
            case SORT_LIMIT:
                menu = MENU_JUMP_LIMIT;
                break;
            case SORT_NEW:
                menu = MENU_JUMP_NEW;
                break;
            default:
                menu = -1;
                found = 0;
                break;
            }
        } else {
            menu = place->menu;
        }
        x = place->x;
        y = place->y;
        aboutCard = 0;
        if (!found) {
            return 0;
        }
    } else {
        i = Ov006_GetSelectedIndex(page, page->list);
        if (i < 0) {
            return 0;
        }
        card = Ov006_GetShownCard(store, page->list, i, view->pictures);
        amount = Ov006_GetCardAmount(store, page->list, card);
        if (!(page->mode == PAGE_DECK_EDIT && page->list == LIST_TRUNK)) {
            if (amount == 0) {
                return 0;
            }
        }
        frame = Card_GetFrame(card);
        switch (page->list) {
        case LIST_TRUNK:
            if (page->mode == PAGE_TRADE_LIST) {
                menu = MENU_TRUNK_TRADE_CARD;
            } else if (frame == FRAME_FUSION) {
                menu = MENU_TRUNK_FUSION_CARD;
            } else {
                menu = MENU_TRUNK_CARD;
            }
            if (amount == 0) {
                menu = MENU_MISSING_CARD;
            }
            break;
        case LIST_DECK:
            if (page->mode == PAGE_SIDE_EXCHANGE) {
                menu = MENU_EXCHANGE_DECK_CARD;
            } else if (page->mode == PAGE_TRADE_LIST) {
                menu = MENU_TRADE_CARD;
            } else {
                menu = MENU_DECK_CARD;
            }
            break;
        case LIST_SIDE:
            if (page->mode == PAGE_SIDE_EXCHANGE) {
                menu = MENU_EXCHANGE_SIDE_CARD;
            } else {
                menu = MENU_SIDE_CARD;
            }
            break;
        case LIST_FUSION:
            menu = MENU_FUSION_CARD;
            break;
        case LIST_RELATED:
            if (frame == FRAME_FUSION) {
                menu = MENU_RELATED_FUSION_CARD;
            } else {
                menu = MENU_RELATED_CARD;
            }
            break;
        }
        if (page->list == LIST_RELATED) {
            x = view->column * LIST_CARD_STEP + 4;
            y = view->row * LIST_ROW_STEP + 52;
            aboutCard = 1;
        } else {
            x = view->column * LIST_CARD_STEP + 4;
            y = view->row * LIST_ROW_STEP + 20;
            aboutCard = 1;
        }
        if (page->mode == PAGE_DECK_EDIT) {
            Ov006_FindRelatedCards(store, card, 1, 0);
            if (page->mode == PAGE_DECK_EDIT) {
                withMark = 1;
            } else {
                withMark = 0;
            }
            if (Ov006_GetRelatedCount(store) != 0) {
                hasRelated = 1;
            } else {
                hasRelated = 0;
            }
            mark = Card_HasListMark(card);
        } else {
            withMark = 0;
            hasRelated = 0;
            mark = Card_HasListMark(card);
        }
    }
    /* The first tile and the palette. */
    Ov006_SetPopupWindowTiles(popup, 0x322, 13);
    Ov006_SetPopupTextTiles(popup, 2, 14);
    Ov006_SetPopupList(popup, page->list, view->pictures);
    if (aboutCard) {
        Ov006_SetPopupCard(popup, card, withMark, hasRelated, mark);
    }
    Ov006_OpenPopup(popup, menu, -1, x, y);
    if (page->cursorOnList == 0 && chosen->button == BUTTON_SORT) {
        Ov006_SelectPopupItem(popup,
            Ov006_GetIconOfValue(popup, ICONS_SORT, Ov006_GetSortOrder(store, page->list)));
    }
    return 1;
}
