#include "../game/ov006_core.h"

/* Returns 1 when the lists have changed. */
int Ov006_RunListRequest(ListPage *page) {
    CardStore *store = &gOv006_CardStore;
    ListRequest copy;
    ListRequest *request = &copy;
    int changed = 0;
    Dialog *dialog = &gOv006_Dialog;

    Copy32(&page->request, request, sizeof(ListRequest));
    page->request.kind = LIST_REQUEST_NONE;
    page->request.a = 0;
    page->request.b = 0;

    switch (request->kind) {
    case LIST_REQUEST_MOVE: {
        if (request->a != request->b) {
            changed = Ov006_MoveSelectedCard(page, request->a, request->b);
            if (changed != 0) {
                switch (page->mode) {
                case PAGE_SIDE_EXCHANGE:
                    Ov006_UpdateTimeAndDifference(page, 0, 1);
                    Ov006_DrawSideDifference(page);
                    break;
                case PAGE_TRADE_LIST:
                    Ov006_DrawTradeCount(page);
                    break;
                }
            } else {
                PLAY_SOUND(SOUND_UNABLE);
            }
        }
        break;
    }
    case LIST_REQUEST_RELATED:
        Ov006_FindRelatedCards(store, request->a, 0, 1);
        if (page->list != LIST_RELATED) {
            page->listBefore = page->list;
        }
        page->list = LIST_RELATED;
        Ov006_SelectIndex(page, 4, 0);
        Ov006_UpdateListBackground(page);
        Ov006_LimitMenuPosition(page);
        changed = 1;
        page->relatedTo = request->a;
        page->drawRelatedTo = changed;
        break;
    case LIST_REQUEST_MARK: {
        int i;

        Card_SetListMark(request->a, Card_HasListMark(request->a) == 0);
        for (i = 0; i < LISTS; i++) {
            if (Ov006_GetFilter(store, i, FILTER_MARK) >= 0) {
                Ov006_RebuildList(store, i);
                changed = 1;
            }
        }
        break;
    }
    case LIST_REQUEST_SORT:
        Ov006_SetSortOrder(store, page->list, request->a);
        Ov006_RebuildList(store, page->list);
        Ov006_SelectIndex(page, page->list, 0);
        changed = 1;
        break;
    case LIST_REQUEST_FILTER:
        if (request->a < 0) {
            int list = page->list;

            Ov006_SetFilter(store, list, FILTER_MARK, NO_FILTER);
            Ov006_SetFilter(store, list, FILTER_FRAME, NO_FILTER);
            Ov006_SetFilter(store, list, FILTER_LEVEL, NO_FILTER);
            Ov006_SetFilter(store, list, FILTER_ATTRIBUTE, NO_FILTER);
            Ov006_SetFilter(store, list, FILTER_TYPE, NO_FILTER);
            Ov006_SetFilter(store, list, FILTER_ICON, NO_FILTER);
            Ov006_SetFilter(store, list, FILTER_GENRE, NO_FILTER);
        } else {
            Ov006_SetFilter(store, page->list, request->a, request->b);
        }
        Ov006_RebuildList(store, page->list);
        Ov006_SelectIndex(page, page->list, 0);
        changed = 1;
        break;
    case LIST_REQUEST_DIALOG:
        Ov006_SetDialogWindowTiles(dialog, 0x322, 0xd);
        Ov006_SetDialogTextTiles(dialog, 2, 0xe);
        Ov006_OpenDialog(dialog, request->a, request->b);
        break;
    }
    return changed;
}
