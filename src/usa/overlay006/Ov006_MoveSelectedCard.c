#include "../game/ov006_core.h"

#define MAX_COPIES 3                            /* of one card in the deck, side and fusion deck */

/* Returns 1 if one copy moved. Outside the trade list, a fusion card sent to the deck or side
 * deck, or any other card sent to the fusion deck, returns 0 without a dialog. */
int Ov006_MoveSelectedCard(ListPage *page, int to, int from) {
    CardStore *store = &gOv006_CardStore;
    ListView *view = &page->views[page->list];
    int changed = 0;
    int index;
    int card;
    int frame;
    int amount;
    int mode;
    int limit;
    int a;
    int b;
    int count;
    int rows;
    int atEnd;

    index = Ov006_GetSelectedIndex(page, page->list);
    if (index < 0) {
        return changed;
    }
    card = Ov006_GetShownCard(store, page->list, index, view->pictures);
    frame = Card_GetFrame(card);
    if (to == from) {
        return changed;
    }
    mode = page->mode;
    if (mode != PAGE_TRADE_LIST) {
        switch (to) {
        case LIST_DECK:
        case LIST_SIDE:
            if (frame == FRAME_FUSION) {
                return 0;
            }
            break;
        case LIST_FUSION:
            if (frame != FRAME_FUSION) {
                return changed;
            }
            break;
        }
    }
    if (mode == PAGE_SIDE_EXCHANGE) {
        switch (to) {
        case LIST_DECK:
            limit = LIST_SIZE;
            break;
        case LIST_SIDE:
            limit = LIST_SIZE;
            break;
        case LIST_FUSION:
            limit = LIST_SIZE;
            break;
        }
    } else if (mode == PAGE_TRADE_LIST) {
        switch (to) {
        case LIST_DECK:
            limit = MAX_TRADE;
            break;
        }
    } else {
        switch (to) {
        case LIST_DECK:
            limit = MAX_DECK;
            break;
        case LIST_SIDE:
            limit = MAX_SIDE;
            break;
        case LIST_FUSION:
            limit = MAX_FUSION;
            break;
        }
    }
    if (to != LIST_TRUNK && store->amounts[to] >= limit) {
        switch (to) {
        case LIST_DECK:
            page->request.kind = LIST_REQUEST_DIALOG;
            page->request.a = page->mode == PAGE_TRADE_LIST ? DIALOG_TRADE_FULL : DIALOG_DECK_FULL;
            page->request.b = card;
            break;
        case LIST_SIDE:
            page->request.kind = LIST_REQUEST_DIALOG;
            page->request.a = DIALOG_SIDE_FULL;
            page->request.b = card;
            break;
        case LIST_FUSION:
            page->request.kind = LIST_REQUEST_DIALOG;
            page->request.a = DIALOG_FUSION_FULL;
            page->request.b = card;
            break;
        }
        return 0;
    }
    if (from == LIST_TRUNK && mode != PAGE_TRADE_LIST) {
        a = Ov006_CountCardsWithSameName(store, LIST_FUSION, card, 0);
        b = Ov006_CountCardsWithSameName(store, LIST_DECK, card, 0);
        if (a + (b + Ov006_CountCardsWithSameName(store, LIST_SIDE, card, 0)) >= MAX_COPIES) {
            page->request.kind = LIST_REQUEST_DIALOG;
            page->request.a = DIALOG_THREE_COPIES;
            page->request.b = card;
            return 0;
        }
    }
    index = Ov006_GetSelectedIndex(page, from);
    view = &page->views[from];
    rows = from == LIST_RELATED ? RELATED_ROWS : LIST_ROWS;
    if (view->scrolls && view->first >= view->rows - rows) {
        atEnd = 1;
    } else {
        atEnd = 0;
    }
    count = view->count;
    amount = Ov006_GetShownAmount(store, page->list, index, view->pictures);
    Ov006_MoveAndShowCards(store, to, from, card, 1);
    if (amount == 1 && count > 1 && (from != LIST_TRUNK || page->mode == PAGE_DECK_TUNE)) {
        if (view->pictures) {
            if (view->scrolls && atEnd && count % LIST_COLUMNS == 1) {
                view->first--;
                if (index != count - 1) {
                    view->row++;
                }
                changed = 1;
            }
            if (index == count - 1) {
                if (--view->column < 0) {
                    view->column = LIST_COLUMNS - 1;
                    if (changed == 0) {
                        if (--view->row < 0) {
                            view->row = 0;
                        }
                    }
                }
            }
        } else {
            if (view->scrolls && atEnd) {
                changed = 1;
                view->first--;
            }
            if (index == count - 1 && changed == 0) {
                if (--view->row < 0) {
                    view->row = 0;
                }
            }
        }
    }
    if (page->list == LIST_TRUNK) {
        if (page->mode != PAGE_DECK_TUNE) {
            page->keepPictures = 1;
        }
    }
    return 1;
}
