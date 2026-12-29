/* Visit every pack to clear all the new marks. */

#include "../game/deck.h"
#include "../game/shop_stock.h"

int Store_TakeNewPackMarks(void) {
    int i;
    int anyNew;

    anyNew = 0;
    for (i = 0; i < 26; i++) {
        anyNew |= Pack_TakeNewMark(i + 1);
    }
    return anyNew;
}
