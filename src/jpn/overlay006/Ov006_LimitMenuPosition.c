#include "../game/ov006_core.h"

/* Next to the related cards the cursor can only go to three buttons. */
int Ov006_LimitMenuPosition(ListPage *page) {
    int changed = 0;
    int first;
    int last;

    if (page->mode == PAGE_DECK_EDIT || page->mode == PAGE_DECK_TUNE) {
        first = 1;
        last = 3;
    } else {
        first = 0;
        last = 2;
    }
    if (page->buttonPlace < first) {
        page->buttonPlace = first;
        changed = 1;
    } else if (page->buttonPlace > last) {
        page->buttonPlace = last;
        changed = 1;
    }
    return changed;
}
