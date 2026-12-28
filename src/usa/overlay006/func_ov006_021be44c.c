#include "../game/ov006_core.h"

/* The deck has to have as many cards as at the start. Returns 1 when it has. */
int Ov006_AskToFinishSideExchange(ListPage *page) {
    int difference = gOv006_CardStore.amounts[LIST_DECK] - gOv006_CardStore.firstAmounts[LIST_DECK];

    page->request.kind = LIST_REQUEST_DIALOG;
    page->request.a = difference == 0 ? DIALOG_FINISH_SIDE : DIALOG_SIDE_DIFFERS;
    page->request.b = 0;
    return difference == 0 ? 1 : 0;
}
