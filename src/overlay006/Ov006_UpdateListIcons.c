#include "game/ov006_tables.h"

#define SHOWN_COPIES (LIST_ICONS - LIST_ICON_FIRST_COPY)

/* The icons on the buttons for the sort order and the filters, with their shadows, and below the
 * lists a small card for each copy of the chosen one. A request that still has to run counts
 * already. */
int Ov006_UpdateListIcons(ListPage *page, int icons, int copies) {
    int counts[LISTS];
    int lists[SHOWN_COPIES];        /* LIST_... of each small card */
    int indices[SHOWN_COPIES];      /* and which copy it is there */
    CardStore *store;
    CardListIcon *icon;
    ScreenPoint *point;
    void *sprite;
    int picture;
    int j;
    int index;
    int n;
    int k;
    int first;
    int last;
    int id;
    int frame;
    int x;
    int y;
    int flags;
    int i;
    int disabled;
    int value;
    u16 card;
    u32 mode;
    int pos;

    frame = 0;
    mode = page->mode;
    if (mode == PAGE_CARD_LIST) {
        copies = 0;
    }
    store = &gOv006_CardStore;
    switch (mode) {
    case PAGE_DECK_EDIT:
    case PAGE_DECK_TUNE:
    case PAGE_LIMIT_LIST:
        first = LIST_TRUNK;
        last = LIST_FUSION;
        break;
    case PAGE_SIDE_EXCHANGE:
        first = LIST_DECK;
        last = LIST_SIDE;
        break;
    case PAGE_TRADE_LIST:
        first = LIST_TRUNK;
        last = LIST_DECK;
        break;
    case PAGE_CARD_LIST:
        first = LIST_TRUNK;
        last = LIST_TRUNK;
        break;
    default:
        first = LIST_DECK;
        last = LIST_FUSION;
        break;
    }
    for (k = 0; k < LISTS; k++) {
        counts[k] = 0;
    }
    for (k = 0; k < SHOWN_COPIES; k++) {
        lists[k] = NO_LIST;
        indices[k] = 0;
    }
    if (copies) {
        ListView *view = &page->views[page->list];

        id = Ov006_GetSelectedIndex(page, page->list);
        if (id >= 0) {
            card = Ov006_GetShownCard(store, page->list, id, view->pictures);
            frame = Card_GetFrame(card);
            for (k = first; k <= last; k++) {
                counts[k] = Ov006_GetCardAmount(store, k, card);
            }
        }
        n = 0;
        for (k = 0; k < LISTS; k++) {
            index = 0;
            for (j = 0; j < counts[k]; j++) {
                lists[n] = k;
                indices[n] = index;
                index++;
                n++;
            }
        }
    }

    for (i = 0; i < LIST_ICONS; i++) {
        mode = page->mode;
        switch (mode) {
        case PAGE_DECK_EDIT:
        case PAGE_DECK_TUNE:
            icon = &gOv006_ListIconsDeckEdit[i];
            break;
        case PAGE_TRADE_LIST:
            icon = &gOv006_ListIconsTradeList[i];
            break;
        case PAGE_SIDE_EXCHANGE:
        case PAGE_RECIPE:
        case PAGE_LIMIT_LIST:
        case PAGE_CARD_LIST:
        default:
            icon = &gOv006_ListIconsOther[i];
            break;
        }
        picture = 0;
        if (i >= LIST_ICON_SORT && i <= LIST_ICON_FIRST_COPY - 1) {
            if (!icons) {
                continue;
            }
            if (mode != PAGE_DECK_EDIT && mode != PAGE_TRADE_LIST && mode != PAGE_DECK_TUNE
                    && i != LIST_ICON_SORT && i != LIST_ICON_FIRST_SHADOW) {
                continue;
            }
            x = icon->x + 8;
            y = icon->y + 8 + (icon->button == page->button);
            flags = 0x8c1;
            if (i >= LIST_ICON_FIRST_SHADOW && i <= LIST_ICON_FIRST_COPY - 1) {
                flags |= 0x10;
            }
        } else if (i >= LIST_ICON_FIRST_COPY && i <= LIST_ICONS - 1) {
            pos = i - LIST_ICON_FIRST_COPY;
            if (!copies) {
                continue;
            }
            id = lists[pos];
            if (id >= 0) {
                switch (mode) {
                case PAGE_DECK_EDIT:
                case PAGE_DECK_TUNE:
                case PAGE_LIMIT_LIST:
                    point = gOv006_CopyMarksDeckEdit + id;
                    break;
                case PAGE_SIDE_EXCHANGE:
                    point = gOv006_CopyMarksSideExchange + id;
                    break;
                case PAGE_TRADE_LIST:
                    point = gOv006_CopyMarksTradeList + id;
                    break;
                case PAGE_RECIPE:
                case PAGE_CARD_LIST:
                default:
                    point = gOv006_CopyMarksRecipe + id;
                    break;
                }
                x = indices[pos] * 3 + (point->x - ((counts[id] - 1) * 3) / 2);
                y = point->y;
                picture = gOv006_FramePictures[frame];
                flags = 0x8c1;
            } else {
                x = 0;
                y = 0;
                flags = 0;
            }
        }
        disabled = 0;
        switch (icon->button) {
        case BUTTON_BACK:
        case BUTTON_RECIPES:
        case BUTTON_VIEW:
        case BUTTON_JUMP:
        case BUTTON_MORE_TEXT:
        case BUTTON_CLEAR_FILTERS:
            break;
        case BUTTON_SORT:
            value = Ov006_GetSortOrder(store, page->list);
            if (page->request.kind == LIST_REQUEST_SORT) {
                value = page->request.a;
            }
            picture = Ov006_GetIconOfValue(&gOv006_Popup, ICONS_SORT, value);
            break;
        case BUTTON_FILTER_FRAME:
            value = Ov006_GetFilter(store, page->list, FILTER_FRAME);
            if (page->hasFilter && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            if (page->request.kind == LIST_REQUEST_FILTER) {
                if (page->request.a < 0) {
                    value = -1;
                } else if (page->request.a == FILTER_FRAME) {
                    value = page->request.b;
                }
            }
            picture = Ov006_GetIconOfValue(&gOv006_Popup, ICONS_FRAME, value);
            break;
        case BUTTON_FILTER_LEVEL:
            value = Ov006_GetFilter(store, page->list, FILTER_LEVEL);
            if (page->hasFilter && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            if (page->request.kind == LIST_REQUEST_FILTER) {
                if (page->request.a < 0) {
                    value = -1;
                } else if (page->request.a == FILTER_LEVEL) {
                    value = page->request.b;
                }
            }
            picture = Ov006_GetIconOfValue(&gOv006_Popup, ICONS_LEVEL, value);
            break;
        case BUTTON_FILTER_ATTRIBUTE:
            value = Ov006_GetFilter(store, page->list, FILTER_ATTRIBUTE);
            if (page->hasFilter && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            if (page->request.kind == LIST_REQUEST_FILTER) {
                if (page->request.a < 0) {
                    value = -1;
                } else if (page->request.a == FILTER_ATTRIBUTE) {
                    value = page->request.b;
                }
            }
            picture = Ov006_GetIconOfValue(&gOv006_Popup, ICONS_ATTRIBUTE, value);
            break;
        case BUTTON_FILTER_TYPE:
            value = Ov006_GetFilter(store, page->list, FILTER_TYPE);
            if (page->hasFilter && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            if (page->request.kind == LIST_REQUEST_FILTER) {
                if (page->request.a < 0) {
                    value = -1;
                } else if (page->request.a == FILTER_TYPE) {
                    value = page->request.b;
                }
            }
            picture = Ov006_GetIconOfValue(&gOv006_Popup, ICONS_TYPE, value);
            break;
        case BUTTON_FILTER_ICON:
            value = Ov006_GetFilter(store, page->list, FILTER_ICON);
            if (page->hasFilter && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            if (page->request.kind == LIST_REQUEST_FILTER) {
                if (page->request.a < 0) {
                    value = -1;
                } else if (page->request.a == FILTER_ICON) {
                    value = page->request.b;
                }
            }
            picture = Ov006_GetIconOfValue(&gOv006_Popup, ICONS_ICON, value);
            break;
        case BUTTON_FILTER_GENRE:
            value = Ov006_GetFilter(store, page->list, FILTER_GENRE);
            if (page->hasFilter && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            if (page->request.kind == LIST_REQUEST_FILTER) {
                if (page->request.a < 0) {
                    value = -1;
                } else if (page->request.a == FILTER_GENRE) {
                    value = page->request.b;
                }
            }
            picture = Ov006_GetIconOfValue(&gOv006_Popup, ICONS_GENRE, value);
            break;
        case BUTTON_FILTER_MARK:
            value = Ov006_GetFilter(store, page->list, FILTER_MARK);
            if (page->hasFilter && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            if (page->request.kind == LIST_REQUEST_FILTER) {
                if (page->request.a < 0) {
                    value = -1;
                } else if (page->request.a == FILTER_MARK) {
                    value = page->request.b;
                }
            }
            picture = Ov006_GetIconOfValue(&gOv006_Popup, ICONS_MARK, value);
            break;
        }
        if (page->list == LIST_RELATED) {
            if (i != LIST_ICON_SORT && i != LIST_ICON_FIRST_SHADOW) {
                if (i < LIST_ICON_FIRST_COPY || i > LIST_ICONS - 1) {
                    disabled = 1;
                }
            }
        }
        if (disabled) {
            flags |= OBJECT_OFF;
        }
        sprite = Script_FindObject(page->script, OBJECT_SPRITE, i + LIST_SPRITE_FIRST_ICON);
        ScriptObject_SetValue(sprite, VALUE_PICTURE, i);
        ScriptObject_SetValue(sprite, VALUE_X, x);
        ScriptObject_SetValue(sprite, VALUE_Y, y);
        ScriptObject_SetValue(sprite, VALUE_PRIORITY, icon->priority);
        ScriptObject_SetValue(sprite, VALUE_ORDER, icon->order);
        ScriptObject_SetValue(sprite, VALUE_SET, 0);
        ScriptObject_SetValue(sprite, VALUE_SPRITE, picture);
        ScriptObject_SetValue(sprite, VALUE_FLAGS, flags);
    }
    return 1;
}
