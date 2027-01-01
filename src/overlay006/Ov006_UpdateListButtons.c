#include "game/ov006_tables.h"

#define THUMB_WAY 71                /* pixels */
#define THUMB_WAY_RELATED 39

/* Each argument says whether one group of buttons is updated: those at the top, the tabs of the
 * lists, the scroll bar, and the two buttons of each row. */
int Ov006_UpdateListButtons(ListPage *page, int buttons, int lists, int scrollBar, int rows) {
    ButtonSprite *button;
    void *sprite;
    int flags;
    ListView *view = &page->views[page->list];
    int x;
    int y;
    int limit;
    ButtonSprite *related;
    ButtonSprite *deckEdit;
    ButtonSprite *sideExchange;
    ButtonSprite *tradeList;
    ButtonSprite *limitList;
    ButtonSprite *cardList;
    ButtonSprite *recipe;
    int i;

    if (page->mode != PAGE_DECK_EDIT) {
        rows = 0;
    }
    limit = page->list == LIST_RELATED ? RELATED_ROWS : LIST_ROWS;
    related = gOv006_ButtonsRelated;
    deckEdit = gOv006_ButtonsDeckEdit;
    sideExchange = gOv006_ButtonsSideExchange;
    tradeList = gOv006_ButtonsTradeList;
    limitList = gOv006_ButtonsLimitList;
    cardList = gOv006_ButtonsCardList;
    recipe = gOv006_ButtonsRecipe;
    for (i = BUTTON_BACK; i < LIST_BUTTONS; i++, related++, deckEdit++, sideExchange++, tradeList++,
            limitList++, cardList++, recipe++) {
        int picture;
        int disabled;

        if (i >= BUTTON_BACK && i <= BUTTON_FILTER_MARK) {
            if (!buttons) {
                continue;
            }
            switch (page->mode) {
            case PAGE_DECK_EDIT:
            case PAGE_DECK_TUNE:
                break;
            case PAGE_TRADE_LIST:
                if (i != BUTTON_RECIPES) {
                    break;
                } else {
                    continue;
                }
            default:
                if (i == BUTTON_RECIPES) {
                    continue;
                }
                if (i < BUTTON_CLEAR_FILTERS || i > BUTTON_FILTER_MARK) {
                    break;
                } else {
                    continue;
                }
            }
        } else if (i >= BUTTON_FIRST_LIST && i <= BUTTON_LAST_LIST) {
            if (!lists) {
                continue;
            }
            switch (page->mode) {
            case PAGE_DECK_EDIT:
            case PAGE_DECK_TUNE:
            case PAGE_LIMIT_LIST:
                break;
            case PAGE_SIDE_EXCHANGE:
                if (i == BUTTON_FIRST_LIST || i == BUTTON_LAST_LIST) {
                    continue;
                }
                break;
            case PAGE_TRADE_LIST:
                if (i == BUTTON_FIRST_LIST + 2 || i == BUTTON_LAST_LIST) {
                    continue;
                }
                break;
            case PAGE_CARD_LIST:
                continue;
            default:
                if (i != BUTTON_FIRST_LIST) {
                    break;
                } else {
                    continue;
                }
            }
        } else if (i >= BUTTON_SCROLL_BAR && i <= BUTTON_SCROLL_THUMB) {
            if (scrollBar) {
                /* `if (!scrollBar)` gives other code. */
            } else {
                continue;
            }
        } else if (i >= BUTTON_FIRST_RELATED && i <= BUTTON_LAST_MARK) {
            if (rows) {
                /* The same here. */
            } else {
                continue;
            }
        } else if (i >= BUTTON_TURN_INFO && i <= BUTTON_TURN_MODEL) {
            if (!buttons) {
                continue;
            }
            if (page->mode != PAGE_CARD_LIST) {
                continue;
            }
        }
        switch (page->mode) {
        case PAGE_DECK_EDIT:
        case PAGE_DECK_TUNE:
            if (page->list == LIST_RELATED) {
                button = related;
            } else {
                button = deckEdit;
            }
            break;
        case PAGE_SIDE_EXCHANGE:
            button = sideExchange;
            break;
        case PAGE_TRADE_LIST:
            button = tradeList;
            break;
        case PAGE_LIMIT_LIST:
            button = limitList;
            break;
        case PAGE_CARD_LIST:
            button = cardList;
            break;
        default:
            button = recipe;
            break;
        }
        flags = 0;
        if (view->scrolls || i < BUTTON_SCROLL_BAR || i > BUTTON_SCROLL_THUMB
                || i == BUTTON_SCROLL_BAR) {
            if (Ov006_HasMoreCardText(&gOv006_CardInfo) != 0 || i != BUTTON_MORE_TEXT) {
                flags = 0x1c1;
                if (i == page->list + BUTTON_FIRST_LIST) {
                    flags |= 2;
                }
            }
        }
        if (i >= BUTTON_FIRST_RELATED && i <= BUTTON_LAST_MARK) {
            if (view->pictures) {
                flags = 0;
            } else if (page->list == LIST_RELATED) {
                flags = 0;
            } else {
                int index;
                int isRelated;

                if (i >= BUTTON_FIRST_RELATED && i <= BUTTON_LAST_RELATED) {
                    index = i - BUTTON_FIRST_RELATED;
                    isRelated = 1;
                } else {
                    index = i - BUTTON_FIRST_MARK;
                    isRelated = 0;
                }
                if (index >= view->rows - view->first) {
                    flags = 0;
                } else if (isRelated) {
                    if (view->hasRelated[index] == 0) {
                        flags = 0;
                    }
                }
            }
        }
        if (i == page->button) {
            picture = button->pressedPicture;
        } else if (view->scrolls) {
            if ((gOv005_ScrollBar.action == SCROLL_THUMB && i == BUTTON_SCROLL_THUMB)
                    || (gOv005_ScrollBar.action == SCROLL_BACK_ONE && i == BUTTON_SCROLL_BACK)
                    || (gOv005_ScrollBar.action == SCROLL_ON_ONE && i == BUTTON_SCROLL_ON)) {
                picture = button->pressedPicture;
            } else {
                picture = button->picture;
            }
        } else {
            picture = button->picture;
        }
        if (i >= BUTTON_FIRST_MARK && i <= BUTTON_LAST_MARK && flags != 0) {
            if (Card_HasListMark(Ov006_GetShownCard(&gOv006_CardStore, page->list,
                    view->first + (i - BUTTON_FIRST_MARK), view->pictures)) == 0) {
                picture += 2;
            }
        }
        disabled = 0;
        switch (i) {
        case BUTTON_FILTER_FRAME: {
            int value = Ov006_GetFilter(&gOv006_CardStore, page->list, FILTER_FRAME);

            if (page->hasFilter != 0 && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            break;
        }
        case BUTTON_FILTER_LEVEL: {
            int value = Ov006_GetFilter(&gOv006_CardStore, page->list, FILTER_LEVEL);

            if (page->hasFilter != 0 && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            break;
        }
        case BUTTON_FILTER_ATTRIBUTE: {
            int value = Ov006_GetFilter(&gOv006_CardStore, page->list, FILTER_ATTRIBUTE);

            if (page->hasFilter != 0 && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            break;
        }
        case BUTTON_FILTER_TYPE: {
            int value = Ov006_GetFilter(&gOv006_CardStore, page->list, FILTER_TYPE);

            if (page->hasFilter != 0 && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            break;
        }
        case BUTTON_FILTER_ICON: {
            int value = Ov006_GetFilter(&gOv006_CardStore, page->list, FILTER_ICON);

            if (page->hasFilter != 0 && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            break;
        }
        case BUTTON_FILTER_GENRE: {
            int value = Ov006_GetFilter(&gOv006_CardStore, page->list, FILTER_GENRE);

            if (page->hasFilter != 0 && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            break;
        }
        case BUTTON_FILTER_MARK: {
            int value = Ov006_GetFilter(&gOv006_CardStore, page->list, FILTER_MARK);

            if (page->hasFilter != 0 && value < 0) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            break;
        }
        }
        if (page->mode == PAGE_DECK_TUNE && i == BUTTON_RECIPES) {
            disabled = 1;
        }
        if (page->list == LIST_RELATED) {
            if (i != BUTTON_BACK && i != BUTTON_MORE_TEXT && i != BUTTON_VIEW && i != BUTTON_SORT
                    && i != BUTTON_JUMP) {
                if (i < BUTTON_SCROLL_BAR || i > BUTTON_SCROLL_THUMB) {
                    disabled = 1;
                }
            }
        }
        if (disabled) {
            flags |= OBJECT_OFF;
        }
        sprite = Script_FindObject(page->script, OBJECT_SPRITE, i + LIST_SPRITE_FIRST_BUTTON);
        x = button->x;
        y = button->y;
        if (view->scrolls && i == BUTTON_SCROLL_THUMB) {
            int way = page->list == LIST_RELATED ? THUMB_WAY_RELATED : THUMB_WAY;

            y += view->first * way / (view->rows - limit);
        }
        ScriptObject_SetValue(sprite, VALUE_PICTURE, i);
        ScriptObject_SetValue(sprite, VALUE_X, x);
        ScriptObject_SetValue(sprite, VALUE_Y, y);
        ScriptObject_SetValue(sprite, VALUE_PRIORITY, button->priority);
        ScriptObject_SetValue(sprite, VALUE_ORDER, button->order);
        ScriptObject_SetValue(sprite, VALUE_SET, button->set);
        ScriptObject_SetValue(sprite, VALUE_SPRITE, picture);
        ScriptObject_SetValue(sprite, VALUE_FLAGS, flags);
    }
    return 1;
}
