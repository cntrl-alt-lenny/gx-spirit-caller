#include "game/search_key.h"

extern int DwcMatch_RegisterIntKey(unsigned int id, const char *name, const int *value);
extern int DwcMatch_RegisterTextKey(unsigned int id, const char *name, const char *value);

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
