#include "../game/ov006_core.h"

/* Saves which lists show pictures. */
int Ov006_FinishListPage(ListPage *page) {
    u8 *pictures = gSave_ListPictureBits;
    u32 bits = 0;
    int i;
    ListView *view = page->views;

    for (i = 0; i < LISTS; i++, view++) {
        if (view->pictures) {
            bits |= (1 << i);
        }
    }
    if (page->mode == PAGE_LIMIT_LIST) {
        pictures[1] = bits;
    } else if (page->mode == PAGE_CARD_LIST) {
        pictures[2] = bits;
    } else {
        pictures[0] = bits;
    }
    return 1;
}
