#include "../game/ov006_tables.h"

TouchRect gOv006_ListArea = { 0, 30, 255, 165 };

/* What is at a point of the screen. copies and listArea say whether the small cards at the bottom
 * and the area of the list count too. Returns 0 for nothing. */
int Ov006_FindTouchedInList(ListPage *page, int x, int y, int copies, int listArea,
    Touched *touched) {
    ListView *view;
    u32 mode;
    int i;
    int n;
    TouchArea *area;

    view = &page->views[page->list];
    touched->kind = TOUCH_NONE;
    touched->a = 0;
    touched->b = 0;
    mode = page->mode;
    switch (mode) {
    case PAGE_DECK_EDIT:
    case PAGE_SIDE_EXCHANGE:
    case PAGE_TRADE_LIST:
    case PAGE_DECK_TUNE:
        break;
    case PAGE_RECIPE:
    case PAGE_LIMIT_LIST:
    case PAGE_CARD_LIST:
    default:
        copies = 0;
        listArea = 0;
        break;
    }
    if (copies) {
        int index = Ov006_GetSelectedIndex(page, page->list);

        if (index >= 0) {
            int card = Ov006_GetShownCard(&gOv006_CardStore, page->list, index, view->pictures);
            ScreenPoint *deckEdit = gOv006_CopyMarksDeckEdit;
            ScreenPoint *sideExchange = gOv006_CopyMarksSideExchange;
            ScreenPoint *tradeList = gOv006_CopyMarksTradeList;
            ScreenPoint *recipe = gOv006_CopyMarksRecipe;

            for (i = 0; i < LISTS; i++, deckEdit++, sideExchange++, tradeList++, recipe++) {
                int count = Ov006_GetCardAmount(&gOv006_CardStore, i, card);

                if (count > 0) {
                    ScreenPoint *point;
                    short left;
                    short top;
                    short right;
                    short bottom;

                    switch (page->mode) {
                    case PAGE_DECK_EDIT:
                    case PAGE_DECK_TUNE:
                    case PAGE_LIMIT_LIST:
                        point = deckEdit;
                        break;
                    case PAGE_SIDE_EXCHANGE:
                        point = sideExchange;
                        break;
                    case PAGE_TRADE_LIST:
                        point = tradeList;
                        break;
                    case PAGE_RECIPE:
                    case PAGE_CARD_LIST:
                    default:
                        point = recipe;
                        break;
                    }
                    left = point->x - 6 - (count - 1) * 3 / 2;
                    top = point->y - 7;
                    right = point->x + 6 + ((count - 1) * 3 + 1) / 2;
                    bottom = point->y + 7;
                    if (x >= left && y >= top && x <= right && y <= bottom) {
                        touched->kind = TOUCH_COPY;
                        touched->a = i;
                        touched->b = card;
                        return 1;
                    }
                }
            }
        }
    }
    if (listArea) {
        TouchRect *bounds = &gOv006_ListArea;

        if (x >= bounds->left && y >= bounds->top && x <= bounds->right && y <= bounds->bottom) {
            touched->kind = TOUCH_LIST;
            return 1;
        }
    }
    switch (page->mode) {
    case PAGE_DECK_EDIT:
    case PAGE_DECK_TUNE:
        if (page->list == LIST_RELATED) {
            area = gOv006_TouchAreasRelated;
            n = 9;
        } else {
            area = gOv006_TouchAreasDeckEdit;
            n = 26;
        }
        break;
    case PAGE_SIDE_EXCHANGE:
        area = gOv006_TouchAreasSideExchange;
        n = 7;
        break;
    case PAGE_TRADE_LIST:
        area = gOv006_TouchAreasTradeList;
        n = 15;
        break;
    case PAGE_LIMIT_LIST:
        area = gOv006_TouchAreasLimitList;
        n = 9;
        break;
    case PAGE_CARD_LIST:
        area = gOv006_TouchAreasCardList;
        n = 7;
        break;
    default:
        area = gOv006_TouchAreasRecipe;
        n = 8;
        break;
    }
    for (i = 0; i < n; i++, area++) {
        int button = area->button;

        if (button >= BUTTON_FIRST_RELATED && button <= BUTTON_LAST_MARK) {
            int index;
            int isRelated;

            if (view->pictures) {
                continue;
            }
            if (page->list == LIST_RELATED) {
                continue;
            }
            if (button >= BUTTON_FIRST_RELATED && button <= BUTTON_LAST_RELATED) {
                isRelated = 1;
                index = button - BUTTON_FIRST_RELATED;
            } else {
                isRelated = 0;
                index = button - BUTTON_FIRST_MARK;
            }
            if (index >= view->rows - view->first) {
                continue;
            }
            if (isRelated && view->hasRelated[index] == 0) {
                continue;
            }
        }
        if (page->mode == PAGE_DECK_TUNE && button == BUTTON_RECIPES) {
            continue;
        }
        if (Ov006_HasMoreCardText(&gOv006_CardInfo) == 0 && area->button == BUTTON_MORE_TEXT) {
            continue;
        }
        if (x >= area->area.left && y >= area->area.top && x <= area->area.right
                && y <= area->area.bottom) {
            touched->kind = TOUCH_BUTTON;
            touched->a = area->button;
            return 1;
        }
    }
    {
        int column;
        int row;
        int rows;

        rows = page->list == LIST_RELATED ? RELATED_ROWS : LIST_ROWS;
        for (row = 0; row < rows; row++) {
            int centreY;

            if (!(view->first + row >= 0 && view->first + row < view->rows)) {
                if (!(view->first == 0 && row == 0 && view->rows == 0)) {
                    continue;
                }
            }
            centreY = page->list == LIST_RELATED ? 86 + row * 32 : 54 + row * 32;
            if (y < centreY - 13 || y > centreY + 13) {
                continue;
            }
            if (view->pictures) {
                int centreX;

                for (column = 0; column < LIST_COLUMNS; column++) {
                    centreX = 14 + column * 23;
                    if (x >= centreX - 10 && x <= centreX + 10) {
                        touched->kind = TOUCH_CARD;
                        touched->a = column;
                        touched->b = row;
                        return 1;
                    }
                }
            } else {
                if (x >= 4 && x <= 231) {
                    touched->kind = TOUCH_CARD;
                    touched->a = 0;
                    touched->b = row;
                    return 1;
                }
            }
        }
    }
    touched->kind = TOUCH_NONE;
    return 0;
}
