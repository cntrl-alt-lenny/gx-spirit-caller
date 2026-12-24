#include "../game/ov006_core.h"

int Ov006_UpdateHasFilter(ListPage *page) {
    int found = 0;
    int i;

    for (i = 0; i < FILTERS; i++) {
        if (Ov006_GetFilter(&gOv006_CardStore, page->list, i) >= 0) {
            found = 1;
            break;
        }
    }
    page->hasFilter = found;
    return 1;
}
