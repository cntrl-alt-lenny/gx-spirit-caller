#include "../game/ov006_core.h"

/* Scrolls until the cursor is on the screen. Returns 1 if that was necessary. */
int Ov006_BringRowIntoView(ListPage *page, int list) {
    ListView *view = &page->views[list];
    int rows = page->list == LIST_RELATED ? RELATED_ROWS : LIST_ROWS;
    int moved = 0;

    if (view->row < 0) {
        moved = 1;
        while (view->row < 0) {
            view->row += 1;
            view->first -= 1;
        }
    }
    if (view->row >= rows) {
        moved = 1;
        while (view->row >= rows) {
            view->row -= 1;
            view->first += 1;
        }
    }
    return moved;
}
