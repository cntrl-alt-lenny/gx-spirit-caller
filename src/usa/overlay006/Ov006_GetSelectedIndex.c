#include "../game/ov006_core.h"

/* The index of the card at the cursor, or -1. */
int Ov006_GetSelectedIndex(ListPage *page, int list) {
    ListView *view = &page->views[list];
    int index;

    if (view->pictures) {
        index = (view->first + view->row) * LIST_COLUMNS + view->column;
    } else {
        index = view->first + view->row;
    }
    if (index >= view->count) {
        index = -1;
    }
    return index;
}
