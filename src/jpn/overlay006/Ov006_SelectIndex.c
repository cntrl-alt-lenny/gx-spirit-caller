#include "../game/ov006_core.h"

/* Scrolls the selected row to the top if enough rows follow it to fill the screen. */
int Ov006_SelectIndex(ListPage *page, int list, int index) {
    ListView *view = &page->views[list];
    int rows;

    if (index >= view->count && view->count > 0) {
        return 0;
    }
    if (!view->pictures) {
        view->column = 0;
        view->row = index;
        view->first = 0;
    } else {
        view->column = index % LIST_COLUMNS;
        view->row = index / LIST_COLUMNS;
        view->first = 0;
    }
    rows = (page->list == LIST_RELATED) ? RELATED_ROWS : LIST_ROWS;
    while (view->row > 0 && view->rows - view->first > rows) {
        view->row--;
        view->first++;
    }
    return 1;
}
