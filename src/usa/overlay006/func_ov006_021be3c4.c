#include "../game/ov006_core.h"

/* Asks for the dialog at the end, or for the one that says why the deck cannot be used. */
int Ov006_AskToFinishDeck(ListPage *page) {
    CardStore *store = &gOv006_CardStore;
    int count = store->amounts[LIST_DECK];
    int card;

    if (count < MIN_DECK) {
        page->request.kind = LIST_REQUEST_DIALOG;
        page->request.a = DIALOG_DECK_TOO_SMALL;
        page->request.b = 0;
        return 0;
    }
    card = Ov006_FindCardOverLimit(store);
    if (card != 0) {
        page->request.kind = LIST_REQUEST_DIALOG;
        page->request.a = DIALOG_OVER_LIMIT;
        page->request.b = card;
        return 0;
    }
    page->request.kind = LIST_REQUEST_DIALOG;
    page->request.a = DIALOG_FINISH_DECK;
    page->request.b = 0;
    return 1;
}
