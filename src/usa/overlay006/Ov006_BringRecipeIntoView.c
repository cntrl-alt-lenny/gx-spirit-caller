#include "../game/ov006_core.h"

/* After the scroll bar the cursor can be off the screen. Returns 1 when the list has moved. */
int Ov006_BringRecipeIntoView(RecipePage *page) {
    ListPlace *place = &page->places[page->kind];
    int moved = 0;

    if (place->row < 0) {
        moved = 1;
        while (place->row < 0) {
            place->row++;
            place->first--;
        }
    }
    if (place->row >= RECIPE_ROWS) {
        moved = 1;
        while (place->row >= RECIPE_ROWS) {
            place->row--;
            place->first++;
        }
    }
    return moved;
}
