#include "../game/ov006_core.h"

/* After the scroll bar the cursor can be off the screen. Returns 1 when the list has moved. */
int Ov006_BringPackIntoView(PackPage *page) {
    ListPlace *place = &page->places[page->place];
    int moved = 0;

    if (place->row < 0) {
        moved = 1;
        while (place->row < 0) {
            place->row++;
            place->first--;
        }
    }
    if (place->row >= PACK_ROWS) {
        moved = 1;
        while (place->row >= PACK_ROWS) {
            place->row--;
            place->first++;
        }
    }
    return moved;
}
