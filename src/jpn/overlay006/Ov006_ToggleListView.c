#include "../game/ov006_core.h"

/* Between pictures and names. The cursor stays on the card. */
int Ov006_ToggleListView(ListPage *page) {
    CardStore *store = &gOv006_CardStore;
    ListView *view = &page->views[page->list];

    if (view->count == 0) {
        view->pictures = !view->pictures;
        view->column = 0;
        view->row = 0;
        view->first = 0;
    } else {
        int selected = Ov006_GetSelectedIndex(page, page->list);
        int index = (selected < 0) ? (view->count - 1) : selected;
        int card = Ov006_GetShownCard(store, page->list, index, view->pictures);

        view->pictures = !view->pictures;
        Ov006_UpdateListView(page);

        {
            int newIndex = Ov006_FindShownCard(store, page->list, card, view->pictures);

            Ov006_SelectIndex(page, page->list, newIndex);
        }
    }
    return 1;
}
