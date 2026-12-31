/* In the European version the pack also becomes the selected one (gOv008_PackList.selected). Here it
 * does not. */
#include "../game/ov008_core.h"

/* Orders every copy of the pack under the cursor. */
void Ov008_OrderAll(void) {
    int i;
    int stock;
    int row;

    gOv008_CopiesPage.marks[1] = 0;
    gOv008_CopiesPage.marks[0] = 0;
    row = gOv008_PackList.column + gOv008_PackList.first;
    stock = gOv008_Shop.packs[row].stock;
    for (i = 0; i < stock; i++) {
        gOv008_CopiesPage.marks[i / 32] |= 1 << (i % 32);
    }
    gOv008_Shop.packs[row].ordered[0] = gOv008_CopiesPage.marks[0];
    gOv008_Shop.packs[row].ordered[1] = gOv008_CopiesPage.marks[1];
    Ov008_UpdateTotalPrice();
    if (gOv008_Shop.cartTimer == 0) {
        gOv008_Shop.cartTimer++;
    }
}
