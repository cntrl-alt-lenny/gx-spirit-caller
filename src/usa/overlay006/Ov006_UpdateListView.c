#include "../game/ov006_core.h"

/* Counts the cards and rows of the list again, and looks which of the rows have related cards. */
int Ov006_UpdateListView(ListPage *page) {
    CardStore *store = &gOv006_CardStore;
    ListView *view = &page->views[page->list];
    int columns;
    int rows;
    int i;

    view->count = Ov006_GetShownCount(store, page->list, page->list == LIST_TRUNK ? 0
        : view->pictures);
    columns = view->pictures ? LIST_COLUMNS : 1;
    rows = page->list == LIST_RELATED ? RELATED_ROWS : LIST_ROWS;
    view->rows = view->pictures ? (view->count + columns - 1) / columns : view->count;
    view->scrolls = view->rows > rows;
    if (page->mode == PAGE_DECK_EDIT) {
        if (view->pictures) {
            MI_CpuFill8(view->hasRelated, 0, sizeof(view->hasRelated));
        } else {
            for (i = 0; i < rows; i++) {
                int card = Ov006_GetShownCard(store, page->list, view->first + i, view->pictures);

                Ov006_FindRelatedCards(store, card, 1, 0);
                view->hasRelated[i] = Ov006_GetRelatedCount(store);
            }
        }
    }
    return 1;
}
