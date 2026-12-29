#include "../game/ov006_core.h"

/* timed only counts for the exchange with the side deck, which has three minutes. */
int Ov006_InitListPage(ListPage *page, int mode, int timed) {
    u8 *pictures;
    int i;
    ListView *view;

    Fill32(0, &gOv006_ListPage, sizeof(ListPage));
    page->step = 0;
    page->frame = 0;
    if (mode != PAGE_SIDE_EXCHANGE) {
        timed = 0;
    }
    page->mode = mode;
    page->timed = timed;
    if (timed) {
        page->startFrame = gSharedState.frame;
        page->extraFrames = 0;
        page->secondsLeft = 180;
    }
    page->cursorOnList = 1;
    switch (page->mode) {
    case PAGE_TRADE_LIST:
    case PAGE_LIMIT_LIST:
    case PAGE_CARD_LIST:
        page->buttonPlace = 0;
        page->list = LIST_TRUNK;
        break;
    case PAGE_DECK_TUNE:
        page->buttonPlace = 1;
        page->list = LIST_DECK;
        break;
    default:
        page->buttonPlace = 0;
        page->list = LIST_DECK;
        break;
    }
    i = 0;
    pictures = gSave.listPictureBits;
    view = page->views;
    for (; i < LISTS; i++, view++) {
        view->column = 0;
        view->row = 0;
        view->first = 0;
        if (page->mode == PAGE_LIMIT_LIST) {
            view->pictures = (pictures[1] & (1 << i)) != 0;
        } else if (page->mode == PAGE_CARD_LIST) {
            view->pictures = (pictures[2] & (1 << i)) != 0;
        } else {
            view->pictures = (pictures[0] & (1 << i)) != 0;
        }
    }
    return 1;
}
