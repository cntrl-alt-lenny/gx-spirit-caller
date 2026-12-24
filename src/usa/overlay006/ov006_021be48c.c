#include "../game/ov006_core.h"

int Ov006_AskToFinishTradeList(ListPage *page) {
    page->request.kind = LIST_REQUEST_DIALOG;
    page->request.a = DIALOG_FINISH_TRADE;
    page->request.b = 0;
    return 1;
}
