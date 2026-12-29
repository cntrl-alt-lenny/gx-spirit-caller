#include "../game/dwc_search.h"
#include "game/search_key.h"

void Wifi_RegisterSearchKeys(SearchKey *e, int n) {
    int i;

    for (i = 0; i < n; i++, e++) {
        if (e->isUsed != 0) {
            if (e->isText == 0) {
                e->id = DwcMatch_RegisterIntKey(e->id, e->name, &e->value);
            } else {
                e->id = DwcMatch_RegisterTextKey(e->id, e->name, e->text);
            }
            if (e->id == 0) {
                return;
            }
        }
    }
}
